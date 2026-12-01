/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_PREFS_PREF_PATH_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_PREFS_PREF_PATH_UTIL_H_

#include <string_view>

namespace crux_ads {

bool DoesMatchUserHasJoinedCruxRewardsPrefPath(std::string_view path);

bool DoesMatchNewTabPageAdsEnabledPrefPath(std::string_view path);

bool DoesMatchNotificationAdsEnabledPrefPath(std::string_view path);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_PREFS_PREF_PATH_UTIL_H_
