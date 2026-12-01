/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/ad_units/notification_ad/notification_ad_handler_util.h"

#include "crux/components/crux_ads/core/internal/ads_client/ads_client_util.h"
#include "crux/components/crux_ads/core/internal/application_state/browser_manager.h"
#include "crux/components/crux_ads/core/internal/common/operating_system/operating_system_util.h"
#include "crux/components/crux_ads/core/internal/settings/settings.h"
#include "crux/components/crux_ads/core/public/ads_client/ads_client.h"

namespace crux_ads {

bool ShouldServe() {
  return IsNotificationAdsEnabled();
}

bool CanServeIfUserIsActive() {
  return !IsMobile();
}

bool CanServeAtRegularIntervals() {
  return IsMobile();
}

bool ShouldServeAtRegularIntervals() {
  return ShouldServe() &&
         (BrowserManager::GetInstance().IsInForeground() ||
          GetAdsClient().CanShowNotificationAdsWhileBrowserIsBackgrounded()) &&
         GetMaximumNotificationAdsPerHour() > 0;
}

}  // namespace crux_ads
