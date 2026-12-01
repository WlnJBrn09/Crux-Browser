/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_engagement/site_visit/site_visit_util.h"

#include <utility>

#include "base/notreached.h"
#include "crux/components/crux_ads/core/internal/application_state/browser_manager.h"
#include "crux/components/crux_ads/core/internal/settings/settings.h"
#include "crux/components/crux_ads/core/internal/tabs/tab_manager.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "crux/components/crux_ads/core/public/common/url/url_util.h"
#include "url/gurl.h"

namespace crux_ads {

bool IsAllowedToLandOnPage(mojom::AdType mojom_ad_type) {
  switch (mojom_ad_type) {
    case mojom::AdType::kNewTabPageAd: {
      // Only if:
      // - New tab page ads are enabled and the user has joined Crux
      //   Rewards.
      return IsNewTabPageAdsEnabled() && UserHasJoinedCruxRewards();
    }

    case mojom::AdType::kNotificationAd: {
      // Only if:
      // - Notification ads are enabled. Notification ads cannot be enabled
      //   without joining Crux Rewards.
      return IsNotificationAdsEnabled();
    }

    case mojom::AdType::kSearchResultAd: {
      // Only if:
      // - Sponsored ads are enabled and the user has joined Crux
      //   Rewards.
      return UserHasJoinedCruxRewards() && IsSponsoredAdsEnabled();
    }

    case mojom::AdType::kUndefined: {
      break;
    }
  }

  NOTREACHED() << "Unexpected value for mojom::AdType: "
               << std::to_underlying(mojom_ad_type);
}

bool ShouldResumePageLand(int32_t tab_id) {
  return TabManager::GetInstance().IsVisible(tab_id) &&
         BrowserManager::GetInstance().IsActive() &&
         BrowserManager::GetInstance().IsInForeground();
}

bool DidLandOnPage(int32_t tab_id, const GURL& url) {
  std::optional<TabInfo> tab = TabManager::GetInstance().MaybeGetForId(tab_id);
  if (!tab) {
    // The tab has been closed.
    return false;
  }

  return DomainOrHostExists(tab->redirect_chain, url);
}

}  // namespace crux_ads
