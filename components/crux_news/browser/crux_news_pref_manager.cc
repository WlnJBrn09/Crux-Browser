// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_news/browser/crux_news_pref_manager.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "base/containers/flat_map.h"
#include "base/functional/bind.h"
#include "base/uuid.h"
#include "crux/components/crux_news/browser/crux_news_p3a.h"
#include "crux/components/crux_news/browser/channel_migrator.h"
#include "crux/components/crux_news/common/crux_news.mojom.h"
#include "crux/components/crux_news/common/pref_names.h"
#include "crux/components/crux_news/common/subscriptions_snapshot.h"
#include "components/prefs/pref_change_registrar.h"
#include "components/prefs/pref_service.h"
#include "components/prefs/scoped_user_pref_update.h"
#include "third_party/abseil-cpp/absl/container/flat_hash_set.h"

namespace crux_news {

CruxNewsPrefManager::CruxNewsPrefManager(PrefService& prefs) : prefs_(prefs) {
  pref_change_registrar_.Init(&*prefs_);
  pref_change_registrar_.Add(
      prefs::kCruxNewsChannels,
      base::BindRepeating(&CruxNewsPrefManager::NotifyChannelsChanged,
                          base::Unretained(this)));
  pref_change_registrar_.Add(
      prefs::kCruxNewsDirectFeeds,
      base::BindRepeating(&CruxNewsPrefManager::NotifyPublishersChanged,
                          base::Unretained(this)));
  pref_change_registrar_.Add(
      prefs::kCruxNewsSources,
      base::BindRepeating(&CruxNewsPrefManager::NotifyPublishersChanged,
                          base::Unretained(this)));
  pref_change_registrar_.Add(
      prefs::kCruxNewsOptedIn,
      base::BindRepeating(&CruxNewsPrefManager::NotifyConfigChanged,
                          base::Unretained(this)));
  pref_change_registrar_.Add(
      prefs::kNewTabPageShowToday,
      base::BindRepeating(&CruxNewsPrefManager::NotifyConfigChanged,
                          base::Unretained(this)));
  pref_change_registrar_.Add(
      prefs::kCruxNewsOpenArticlesInNewTab,
      base::BindRepeating(&CruxNewsPrefManager::NotifyConfigChanged,
                          base::Unretained(this)));
}

CruxNewsPrefManager::~CruxNewsPrefManager() = default;

void CruxNewsPrefManager::AddObserver(PrefObserver* observer) {
  observers_.AddObserver(observer);
}

void CruxNewsPrefManager::RemoveObserver(PrefObserver* observer) {
  observers_.RemoveObserver(observer);
}

bool CruxNewsPrefManager::IsEnabled() {
  return crux_news::IsEnabled(&*prefs_);
}

crux_news::mojom::ConfigurationPtr CruxNewsPrefManager::GetConfig() {
  auto result = crux_news::mojom::Configuration::New();
  result->isOptedIn = prefs_->GetBoolean(prefs::kCruxNewsOptedIn);
  result->showOnNTP = prefs_->GetBoolean(prefs::kNewTabPageShowToday);
  result->openArticlesInNewTab =
      prefs_->GetBoolean(prefs::kCruxNewsOpenArticlesInNewTab);

  return result;
}

void CruxNewsPrefManager::SetConfig(
    crux_news::mojom::ConfigurationPtr config) {
  prefs_->SetBoolean(prefs::kCruxNewsOptedIn, config->isOptedIn);
  prefs_->SetBoolean(prefs::kNewTabPageShowToday, config->showOnNTP);
  prefs_->SetBoolean(prefs::kCruxNewsOpenArticlesInNewTab,
                     config->openArticlesInNewTab);
}

SubscriptionsSnapshot CruxNewsPrefManager::GetSubscriptions() {
  absl::flat_hash_set<std::string> disabled_publishers;
  absl::flat_hash_set<std::string> enabled_publishers;
  auto& subscriptions = prefs_->GetDict(prefs::kCruxNewsSources);
  for (const auto&& [publisher_id, subscribed] : subscriptions) {
    if (subscribed.GetBool()) {
      enabled_publishers.insert(publisher_id);
    } else {
      disabled_publishers.insert(publisher_id);
    }
  }

  return SubscriptionsSnapshot(std::move(enabled_publishers),
                               std::move(disabled_publishers), GetDirectFeeds(),
                               GetChannels());
}

void CruxNewsPrefManager::SetPublisherSubscribed(
    const std::string& publisher_id,
    crux_news::mojom::UserEnabled enabled) {
  bool is_direct_feed = std::ranges::contains(
      GetDirectFeeds(), publisher_id,
      [](const auto& direct_feed) { return direct_feed.id; });

  if (is_direct_feed && enabled == mojom::UserEnabled::DISABLED) {
    ScopedDictPrefUpdate update(&*prefs_, prefs::kCruxNewsDirectFeeds);
    update->Remove(publisher_id);
  } else if (!is_direct_feed) {
    ScopedDictPrefUpdate update(&*prefs_, prefs::kCruxNewsSources);
    if (enabled == mojom::UserEnabled::NOT_MODIFIED) {
      update->Remove(publisher_id);
    } else {
      update->Set(publisher_id, enabled == mojom::UserEnabled::ENABLED);
    }
  }
}

std::string CruxNewsPrefManager::AddDirectPublisher(const GURL& url,
                                                     const std::string& title) {
  const auto& direct_feeds = GetDirectFeeds();
  auto match = std::ranges::find_if(
      direct_feeds, [url](const auto& feed) { return feed.url == url; });
  if (match != direct_feeds.end()) {
    return match->id;
  }

  // UUID for each entry as feed url might change via redirects etc
  auto entry_id = base::Uuid::GenerateRandomV4().AsLowercaseString();
  std::string entry_title = title.empty() ? url.spec() : title;

  // We use a dictionary pref, but that's to reserve space for more
  // future customization on a feed. For now we just store a bool, and
  // remove the entire entry if a user unsubscribes from a user feed.
  ScopedDictPrefUpdate update(&*prefs_, prefs::kCruxNewsDirectFeeds);
  base::DictValue value;
  value.Set(prefs::kCruxNewsDirectFeedsKeySource, url.spec());
  value.Set(prefs::kCruxNewsDirectFeedsKeyTitle, entry_title);
  update->SetByDottedPath(entry_id, std::move(value));

  return entry_id;
}

void CruxNewsPrefManager::SetChannelSubscribed(const std::string& locale,
                                                const std::string& channel,
                                                bool subscribed) {
  ScopedDictPrefUpdate update(&*prefs_, prefs::kCruxNewsChannels);
  auto* dict = update->EnsureDict(locale);
  if (!subscribed) {
    dict->Remove(channel);
  } else {
    dict->Set(channel, true);
  }
}

std::vector<DirectFeed> CruxNewsPrefManager::GetDirectFeeds() {
  std::vector<DirectFeed> result;
  const auto& direct_feeds = prefs_->GetDict(prefs::kCruxNewsDirectFeeds);
  for (const auto&& [key, value] : direct_feeds) {
    // Non dict values will be flagged as an issue elsewhere.
    if (!value.is_dict()) {
      continue;
    }

    result.push_back({
        .id = key,
        .url = GURL(
            *value.GetDict().FindString(prefs::kCruxNewsDirectFeedsKeySource)),
        .title =
            *value.GetDict().FindString(prefs::kCruxNewsDirectFeedsKeyTitle),
    });
  }
  return result;
}

void CruxNewsPrefManager::ClearPrefs() {
  ScopedDictPrefUpdate update_channels(&*prefs_, prefs::kCruxNewsChannels);
  update_channels->clear();

  ScopedDictPrefUpdate update_direct(&*prefs_, prefs::kCruxNewsDirectFeeds);
  update_direct->clear();

  ScopedDictPrefUpdate update_sources(&*prefs_, prefs::kCruxNewsSources);
  update_sources->clear();
}

base::flat_map<std::string, std::vector<std::string>>
CruxNewsPrefManager::GetChannels() {
  base::flat_map<std::string, std::vector<std::string>> result;

  auto& pref = prefs_->GetDict(prefs::kCruxNewsChannels);

  for (const auto&& [locale, channels] : pref) {
    std::vector<std::string> subscribed;

    auto& entries = channels.GetDict();
    for (const auto&& [channel, is_subscribed] : entries) {
      if (is_subscribed.GetIfBool().value_or(false)) {
        subscribed.push_back(GetMigratedChannel(channel));
      }
    }

    if (!subscribed.empty()) {
      result[locale] = std::move(subscribed);
    }
  }
  return result;
}

void CruxNewsPrefManager::NotifyChannelsChanged() {
  for (auto& obs : observers_) {
    obs.OnChannelsChanged();
  }
}

void CruxNewsPrefManager::NotifyPublishersChanged() {
  for (auto& obs : observers_) {
    obs.OnPublishersChanged();
  }
}

void CruxNewsPrefManager::NotifyConfigChanged() {
  for (auto& obs : observers_) {
    obs.OnConfigChanged();
  }
}

}  // namespace crux_news
