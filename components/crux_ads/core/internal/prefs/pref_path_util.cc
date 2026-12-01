/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/prefs/pref_path_util.h"

#include <string_view>

#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/ntp_background_images/common/pref_names.h"

namespace crux_ads {

bool DoesMatchUserHasJoinedCruxRewardsPrefPath(std::string_view path) {
  return path == crux_rewards::prefs::kEnabled;
}

bool DoesMatchNewTabPageAdsEnabledPrefPath(std::string_view path) {
  return path == ntp_background_images::prefs::kNewTabPageShowBackgroundImage ||
         path == prefs::kSponsoredEnabled;
}

bool DoesMatchNotificationAdsEnabledPrefPath(std::string_view path) {
  return path == prefs::kNotificationsEnabled;
}

}  // namespace crux_ads
