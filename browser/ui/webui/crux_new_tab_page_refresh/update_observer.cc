// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/crux_new_tab_page_refresh/update_observer.h"

#include <utility>
#include <vector>

#include "crux/browser/ntp_background/ntp_background_prefs.h"
#include "crux/browser/ui/webui/crux_new_tab_page_refresh/top_sites_facade.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_perf_predictor/common/pref_names.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_search_conversion/pref_names.h"
#include "crux/components/crux_shields/core/common/pref_names.h"
#include "crux/components/crux_talk/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/ntp_background_images/common/pref_names.h"
#include "chrome/browser/new_tab_page/prefs/ntp_pref_names.h"
#include "chrome/common/pref_names.h"

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/components/crux_rewards/core/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_TALK)
#include "crux/components/crux_talk/pref_names.h"
#endif

namespace crux_new_tab_page_refresh {

UpdateObserver::UpdateObserver(PrefService& pref_service,
                               TopSitesFacade* top_sites_facade) {
  pref_change_registrar_.Init(&pref_service);

  // Sponsored site tiles need both prefs enabled to show, so turning either
  // one off should also hide the tiles.
  AddPrefListener(ntp_background_images::prefs::kNewTabPageShowBackgroundImage,
                  {Source::kBackgrounds, Source::kTopSites});
#if BUILDFLAG(ENABLE_CRUX_ADS)
  AddPrefListener(crux_ads::prefs::kSponsoredEnabled,
                  {Source::kBackgrounds, Source::kTopSites});
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
  AddPrefListener(NTPBackgroundPrefs::kPrefName, Source::kBackgrounds);
  AddPrefListener(NTPBackgroundPrefs::kCustomImageListPrefName,
                  Source::kBackgrounds);

  AddPrefListener(crux_search_conversion::prefs::kShowNTPSearchBox,
                  Source::kSearch);
  AddPrefListener(prefs::kSearchSuggestEnabled, Source::kSearch);
  AddPrefListener(crux_search_conversion::prefs::kDismissed, Source::kSearch);

  AddPrefListener(ntp_prefs::kNtpShortcutsVisible, Source::kTopSites);
  AddPrefListener(ntp_prefs::kNtpCustomLinksVisible, Source::kTopSites);

  AddPrefListener(kNewTabPageShowClock, Source::kClock);
  AddPrefListener(kNewTabPageClockFormat, Source::kClock);

  AddPrefListener(kNewTabPageShowStats, Source::kShieldsStats);
  AddPrefListener(crux_shields::prefs::kAdsBlocked, Source::kShieldsStats);
  AddPrefListener(crux_shields::prefs::kTrackersBlocked,
                  Source::kShieldsStats);
  AddPrefListener(crux_perf_predictor::prefs::kBandwidthSavedBytes,
                  Source::kShieldsStats);

#if BUILDFLAG(ENABLE_CRUX_TALK)
  AddPrefListener(crux_talk::prefs::kNewTabPageShowCruxTalk, Source::kTalk);
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  AddPrefListener(kNewTabPageShowRewards, Source::kRewards);
  AddPrefListener(crux_rewards::prefs::kExternalWalletType, Source::kTopSites);
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
  AddPrefListener(kNewTabPageShowCruxVPN, Source::kVPN);
#endif

  if (top_sites_facade) {
    top_sites_facade->SetSitesUpdatedCallback(
        base::BindRepeating(&UpdateObserver::OnUpdate,
                            weak_factory_.GetWeakPtr(), Source::kTopSites));
  }
}

UpdateObserver::~UpdateObserver() = default;

void UpdateObserver::SetCallback(
    base::RepeatingCallback<void(Source)> callback) {
  callback_ = std::move(callback);
}

void UpdateObserver::OnUpdate(Source update_source) {
  if (callback_) {
    callback_.Run(update_source);
  }
}

void UpdateObserver::OnPrefChanged(Source update_kind,
                                   const std::string& path) {
  OnUpdate(update_kind);
}

void UpdateObserver::AddPrefListener(const std::string& path,
                                     Source update_source) {
  pref_change_registrar_.Add(
      path, base::BindRepeating(&UpdateObserver::OnPrefChanged,
                                weak_factory_.GetWeakPtr(), update_source));
}

void UpdateObserver::AddPrefListener(
    const std::string& path,
    std::initializer_list<Source> update_sources) {
  pref_change_registrar_.Add(
      path,
      base::BindRepeating(
          [](base::WeakPtr<UpdateObserver> self,
             std::vector<Source> update_sources) {
            if (self) {
              for (Source update_source : update_sources) {
                self->OnUpdate(update_source);
              }
            }
          },
          weak_factory_.GetWeakPtr(), std::vector<Source>(update_sources)));
}

}  // namespace crux_new_tab_page_refresh
