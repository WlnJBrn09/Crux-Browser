/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"

#include "crux/components/crux_ads/core/internal/common/test/profile_pref_value_test_util.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/ntp_background_images/common/pref_names.h"

namespace crux_ads::test {

void DisableCruxRewards() {
  SetProfileBooleanPrefValue(crux_rewards::prefs::kEnabled, false);
  DisconnectExternalCruxRewardsWallet();
}

void DisconnectExternalCruxRewardsWallet() {
  SetProfileStringPrefValue(crux_rewards::prefs::kExternalWalletType, "");
}

void DisableNotificationAds() {
  SetProfileBooleanPrefValue(prefs::kNotificationsEnabled, false);
}

void SetMaximumNotificationAdsPerHour(int max_ads_per_hour) {
  SetProfileInt64PrefValue(prefs::kMaximumNotificationAdsPerHour,
                           max_ads_per_hour);
}

void DisableSponsoredAds() {
  SetProfileBooleanPrefValue(prefs::kSponsoredEnabled, false);
}

void DisableNewTabPageBackgroundImages() {
  SetProfileBooleanPrefValue(
      ntp_background_images::prefs::kNewTabPageShowBackgroundImage, false);
}

void DisableAllAds() {
  DisableNotificationAds();
  DisableSponsoredAds();
  DisableNewTabPageBackgroundImages();
}

}  // namespace crux_ads::test
