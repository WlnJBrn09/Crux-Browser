/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SETTINGS_SETTINGS_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SETTINGS_SETTINGS_H_

namespace crux_ads {

bool UserHasJoinedCruxRewards();
bool UserHasJoinedCruxRewardsAndNotConnectedWallet();
bool UserHasJoinedCruxRewardsAndConnectedWallet();

bool IsNotificationAdsEnabled();
int GetMaximumNotificationAdsPerHour();

bool IsSponsoredAdsEnabled();

bool IsNewTabPageAdsEnabled();

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SETTINGS_SETTINGS_H_
