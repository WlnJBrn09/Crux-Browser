/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SETTINGS_TEST_SETTINGS_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SETTINGS_TEST_SETTINGS_TEST_UTIL_H_

namespace crux_ads::test {

void DisableCruxRewards();
void DisconnectExternalCruxRewardsWallet();

void DisableNotificationAds();
void SetMaximumNotificationAdsPerHour(int max_ads_per_hour);

void DisableSponsoredAds();

void DisableNewTabPageBackgroundImages();

void DisableAllAds();

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SETTINGS_TEST_SETTINGS_TEST_UTIL_H_
