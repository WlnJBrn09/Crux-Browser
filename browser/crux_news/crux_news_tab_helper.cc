// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#include "crux/browser/crux_news/crux_news_tab_helper.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "base/check.h"
#include "base/check_is_test.h"
#include "base/check_op.h"
#include "base/containers/flat_set.h"
#include "base/functional/bind.h"
#include "base/functional/callback_helpers.h"
#include "base/memory/weak_ptr.h"
#include "crux/browser/crux_news/crux_news_controller_factory.h"
#include "crux/browser/crux_news/rss_links_fetcher.h"
#include "crux/components/crux_news/browser/crux_news_controller.h"
#include "crux/components/crux_news/common/crux_news.mojom.h"
#include "crux/components/crux_news/common/pref_names.h"
#include "chrome/browser/profiles/profile.h"
#include "components/tabs/public/tab_interface.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/browser_thread.h"
#include "content/public/browser/page.h"
#include "content/public/browser/render_frame_host.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_contents_observer.h"
#include "content/public/browser/web_contents_user_data.h"
#include "services/network/public/cpp/ip_address_space_util.h"
#include "services/network/public/mojom/ip_address_space.mojom.h"
#include "url/gurl.h"
#include "url/origin.h"

namespace {

// Returns true if |url| can be determined, from the URL alone, to point at the
// loopback or local network (i.e. it isn't a public address). This catches IP
// literals (in any of their forms, including 0.0.0.0 and IPv4-mapped IPv6
// addresses), `localhost` and `.local` hostnames.
//
// Note that a hostname can also resolve to a local address without it being
// apparent from the URL, so this is not sufficient on its own. Fetches of
// page-provided feed URLs are additionally blocked after DNS resolution by the
// network service - see DirectFeedFetcher.
bool IsKnownLocalNetworkUrl(const GURL& url) {
  auto address_space = network::GetAddressSpaceFromUrl(url);
  return address_space.has_value() &&
         network::IsLessPublicAddressSpace(
             *address_space, network::mojom::IPAddressSpace::kPublic);
}

}  // namespace

CruxNewsTabHelper::FeedDetails::FeedDetails() = default;
CruxNewsTabHelper::FeedDetails::~FeedDetails() = default;
CruxNewsTabHelper::FeedDetails::FeedDetails(FeedDetails&&) = default;
CruxNewsTabHelper::FeedDetails& CruxNewsTabHelper::FeedDetails::operator=(
    CruxNewsTabHelper::FeedDetails&&) = default;

DEFINE_USER_DATA(CruxNewsTabHelper);

// static
CruxNewsTabHelper* CruxNewsTabHelper::From(tabs::TabInterface* tab) {
  return tab ? Get(tab->GetUnownedUserDataHost()) : nullptr;
}

// static
std::unique_ptr<CruxNewsTabHelper> CruxNewsTabHelper::MaybeCreate(
    tabs::TabInterface& tab) {
  if (tab.GetContents()->GetBrowserContext()->IsOffTheRecord()) {
    return nullptr;
  }

  return std::make_unique<CruxNewsTabHelper>(tab);
}

CruxNewsTabHelper::CruxNewsTabHelper(tabs::TabInterface& tab)
    : tabs::ContentsObservingTabFeature(tab),
      controller_(crux_news::CruxNewsControllerFactory::GetForBrowserContext(
          tab.GetContents()->GetBrowserContext())),
      scoped_unowned_user_data_(tab.GetUnownedUserDataHost(), *this) {
  CHECK(!tab.GetContents()->GetBrowserContext()->IsOffTheRecord());

  if (controller_) {
    pref_observation_.Observe(&controller_->prefs());
    UpdatePageFeed();
  } else {
    CHECK_IS_TEST();
  }
}

CruxNewsTabHelper::~CruxNewsTabHelper() = default;

const std::vector<GURL> CruxNewsTabHelper::GetAvailableFeedUrls() {
  std::vector<GURL> feeds;
  base::flat_set<GURL> seen_feeds;

  if (default_feed_) {
    seen_feeds.insert(default_feed_->feed_source);
    feeds.push_back(default_feed_->feed_source);
  }

  for (const auto& rss_feed : rss_page_feeds_) {
    if (seen_feeds.contains(rss_feed.feed_url)) {
      continue;
    }

    seen_feeds.insert(rss_feed.feed_url);
    feeds.push_back(rss_feed.feed_url);
  }

  return feeds;
}

bool CruxNewsTabHelper::IsSubscribed(const GURL& feed_url) {
  if (default_feed_ && default_feed_->feed_source == feed_url) {
    return crux_news::IsSubscribed(default_feed_);
  }

  auto it = std::ranges::find(rss_page_feeds_, feed_url,
                              [](const auto& feed) { return feed.feed_url; });
  if (it == rss_page_feeds_.end()) {
    return false;
  }

  return it->subscribed;
}

bool CruxNewsTabHelper::IsSubscribed() {
  return (default_feed_ && crux_news::IsSubscribed(default_feed_)) ||
         std::ranges::any_of(rss_page_feeds_,
                             [](const auto& feed) { return feed.subscribed; });
}

std::string CruxNewsTabHelper::GetTitleForFeedUrl(const GURL& feed_url) {
  // If there's a default publisher for this |feed_url| we should use it's
  // title.
  if (default_feed_ && default_feed_->feed_source == feed_url) {
    return default_feed_->publisher_name;
  }

  // Otherwise, find the |FeedDetails| for this |feed_url|.
  auto it =
      std::ranges::find(rss_page_feeds_, feed_url, &FeedDetails::feed_url);
  // If we don't have any details, return the empty string as we don't know what
  // the title should be.
  if (it == rss_page_feeds_.end()) {
    return "";
  }

  // Return our cached title, if we have one.
  if (!it->title.empty()) {
    return it->title;
  }

  // If we have an entry, but don't have a title for it, we should request the
  // feed (if we haven't already). Observers will be notified once the feed
  // resolves and we extract a title.
  if (!it->requested_feed) {
    const auto url = web_contents()->GetLastCommittedURL();
    // Use the active tab's origin as the request initiator so the feed request
    // carries a Sec-Fetch-Site header reflecting its relationship to the page.
    const auto initiator_origin =
        web_contents()->GetPrimaryMainFrame()->GetLastCommittedOrigin();
    controller_->FindFeeds(
        feed_url, initiator_origin,
        base::BindOnce(&CruxNewsTabHelper::OnFoundFeedData,
                       weak_ptr_factory_.GetWeakPtr(), feed_url, url));
    it->requested_feed = true;
  }

  // In the meantime, use the feed_url as the title. Observers will be
  // notified when we receive a title.
  return feed_url.spec();
}

void CruxNewsTabHelper::ToggleSubscription(const GURL& feed_url) {
  bool subscribed = IsSubscribed(feed_url);
  // Use the active tab's origin as the request initiator. As well as making the
  // request carry an appropriate Sec-Fetch-Site header, this marks the request
  // as being made on behalf of a web page, which prevents it from reaching the
  // local network.
  const auto initiator_origin =
      web_contents()->GetPrimaryMainFrame()->GetLastCommittedOrigin();
  controller_->GetPublisherForFeed(
      feed_url,
      base::BindOnce(
          [](base::WeakPtr<CruxNewsTabHelper> tab_helper, bool subscribed,
             GURL feed_url, url::Origin initiator_origin,
             crux_news::mojom::PublisherPtr publisher) {
            if (!tab_helper) {
              return;
            }

            if (publisher) {
              tab_helper->controller_->SetPublisherPref(
                  publisher->publisher_id,
                  subscribed ? crux_news::mojom::UserEnabled::DISABLED
                             : crux_news::mojom::UserEnabled::ENABLED);
            } else {
              tab_helper->controller_->SubscribeToNewDirectFeed(
                  feed_url, initiator_origin, base::DoNothing());
            }

            tab_helper->OnPublishersChanged();
          },
          weak_ptr_factory_.GetWeakPtr(), subscribed, feed_url,
          initiator_origin));
}

void CruxNewsTabHelper::OnReceivedRssUrls(const GURL& site_url,
                                           std::vector<GURL> feed_urls) {
  if (site_url != web_contents()->GetLastCommittedURL()) {
    return;
  }

  // For each feed, we need to check if its a combined feed.
  for (const auto& feed_url : feed_urls) {
    // Ignore feeds which point at the local network, as offering them would
    // allow sites to trigger requests to services running on the user's machine
    // or local network. Users can still add these feeds manually from the Crux
    // News settings.
    if (IsKnownLocalNetworkUrl(feed_url)) {
      continue;
    }

    controller_->GetPublisherForFeed(
        feed_url,
        base::BindOnce(
            [](base::WeakPtr<CruxNewsTabHelper> tab_helper, GURL feed_url,
               crux_news::mojom::PublisherPtr publisher) {
              if (!tab_helper) {
                return;
              }

              FeedDetails feed;
              feed.feed_url = feed_url;
              if (publisher) {
                if (publisher->type !=
                    crux_news::mojom::PublisherType::DIRECT_SOURCE) {
                  feed.combined_publisher_id = publisher->publisher_id;
                }
                feed.title = publisher->publisher_name;
                feed.requested_feed = true;
              }
              tab_helper->rss_page_feeds_.push_back(std::move(feed));
              tab_helper->OnPublishersChanged();
            },
            weak_ptr_factory_.GetWeakPtr(), feed_url));
  }
}

void CruxNewsTabHelper::SetDefaultFeedForTesting(
    crux_news::mojom::PublisherPtr publisher) {
  default_feed_ = std::move(publisher);
  AvailableFeedsChanged();
}

void CruxNewsTabHelper::OnFoundFeedData(
    const GURL& feed_url,
    const GURL& site_url,
    std::vector<crux_news::mojom::FeedSearchResultItemPtr> feeds) {
  if (site_url != web_contents()->GetLastCommittedURL()) {
    return;
  }

  if (feeds.empty()) {
    auto to_remove =
        std::ranges::remove(rss_page_feeds_, feed_url, &FeedDetails::feed_url);
    rss_page_feeds_.erase(to_remove.begin(), to_remove.end());
  } else {
    DCHECK_EQ(1u, feeds.size())
        << "As we were passed a FeedURL, this should only find one feed.";

    // Find the FeedDetails this title is for.
    auto result = std::ranges::find_if(
        rss_page_feeds_,
        [feed_url](const auto& detail) { return detail.feed_url == feed_url; });

    // If there was a match, set the title.
    if (result != rss_page_feeds_.end()) {
      result->title = feeds.at(0)->feed_title;
    }
  }

  AvailableFeedsChanged();
}

void CruxNewsTabHelper::AddObserver(PageFeedsObserver* observer) {
  observers_.AddObserver(observer);
}

void CruxNewsTabHelper::RemoveObserver(PageFeedsObserver* observer) {
  observers_.RemoveObserver(observer);
}

bool CruxNewsTabHelper::ShouldFindFeeds() {
  auto* prefs = Profile::FromBrowserContext(web_contents()->GetBrowserContext())
                    ->GetPrefs();
  return crux_news::IsEnabled(prefs) &&
         prefs->GetBoolean(crux_news::prefs::kShouldShowToolbarButton);
}

void CruxNewsTabHelper::OnReceivedNewPublishers(
    crux_news::MojomPublishers publishers) {
  UpdatePageFeed();
  AvailableFeedsChanged();
}

void CruxNewsTabHelper::AvailableFeedsChanged() {
  const auto& feed_urls = GetAvailableFeedUrls();
  for (auto& observer : observers_) {
    observer.OnAvailableFeedsChanged(feed_urls);
  }
}

void CruxNewsTabHelper::PrimaryPageChanged(content::Page& page) {
  ResetPageFeeds();
  UpdatePageFeed();
  AvailableFeedsChanged();
}

void CruxNewsTabHelper::OnDiscardContents(tabs::TabInterface* tab,
                                           content::WebContents* old_contents,
                                           content::WebContents* new_contents) {
  tabs::ContentsObservingTabFeature::OnDiscardContents(tab, old_contents,
                                                       new_contents);
  // The new contents has no page until it reloads.
  ResetPageFeeds();
  AvailableFeedsChanged();
}

void CruxNewsTabHelper::ResetPageFeeds() {
  // Invalidate all weak pointers - we're on a new page now.
  weak_ptr_factory_.InvalidateWeakPtrs();
  rss_page_feeds_.clear();
  default_feed_ = nullptr;
}

void CruxNewsTabHelper::UpdatePageFeed() {
  if (!controller_) {
    CHECK_IS_TEST();
    return;
  }
  controller_->GetPublisherForSite(
      web_contents()->GetLastCommittedURL(),
      base::BindOnce(
          [](base::WeakPtr<CruxNewsTabHelper> tab_helper,
             crux_news::mojom::PublisherPtr publisher) {
            if (!tab_helper) {
              return;
            }

            if (!publisher) {
              tab_helper->default_feed_ = nullptr;
              tab_helper->AvailableFeedsChanged();
              return;
            }

            tab_helper->default_feed_ = std::move(publisher);
            tab_helper->AvailableFeedsChanged();
          },
          weak_ptr_factory_.GetWeakPtr()));
}

void CruxNewsTabHelper::DOMContentLoaded(content::RenderFrameHost* rfh) {
  if (web_contents()->GetPrimaryMainFrame() != rfh) {
    return;
  }

  if (!ShouldFindFeeds()) {
    NotifyDetectionFinished(false);
    return;
  }

  crux_news::FetchRssLinks(
      web_contents()->GetLastCommittedURL(), web_contents(),
      base::BindOnce(&CruxNewsTabHelper::OnRssLinksFetched,
                     weak_ptr_factory_.GetWeakPtr(),
                     web_contents()->GetLastCommittedURL()));
}

void CruxNewsTabHelper::OnRssLinksFetched(const GURL& site_url,
                                           std::vector<GURL> feed_urls) {
  OnReceivedRssUrls(site_url, std::move(feed_urls));
  NotifyDetectionFinished(true);
}

void CruxNewsTabHelper::SetDetectionFinishedCallbackForTesting(
    base::OnceCallback<void(bool)> callback) {
  detection_finished_callback_for_testing_ = std::move(callback);
}

void CruxNewsTabHelper::NotifyDetectionFinished(bool fetched) {
  if (detection_finished_callback_for_testing_) {
    CHECK_IS_TEST();
    std::move(detection_finished_callback_for_testing_).Run(fetched);
  }
}

void CruxNewsTabHelper::OnPublishersChanged() {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  auto subscriptions = controller_->prefs().GetSubscriptions();
  for (auto& feed : rss_page_feeds_) {
    feed.subscribed =
        subscriptions.enabled_publishers().contains(
            feed.combined_publisher_id) ||
        std::ranges::contains(
            subscriptions.direct_feeds(), feed.feed_url,
            [](const auto& direct_feed) { return direct_feed.url; });
  }
  controller_->GetPublishers(
      base::BindOnce(&CruxNewsTabHelper::OnReceivedNewPublishers,
                     weak_ptr_factory_.GetWeakPtr()));
}
