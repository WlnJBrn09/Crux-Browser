/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/settings/settings.h"

#include "base/numerics/safe_conversions.h"
#include "crux/components/crux_ads/core/internal/prefs/pref_util.h"
#include "crux/components/crux_ads/core/public/ad_units/notification_ad/notification_ad_feature.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/ntp_background_images/common/pref_names.h"

namespace crux_ads {

namespace {

bool HasConnectedWallet() {
  return !GetProfileStringPref(crux_rewards::prefs::kExternalWalletType)
              .empty();
}

}  // namespace

bool UserHasJoinedCruxRewards() {
  return GetProfileBooleanPref(crux_rewards::prefs::kEnabled);
}

bool UserHasJoinedCruxRewardsAndNotConnectedWallet() {
  return UserHasJoinedCruxRewards() && !HasConnectedWallet();
}

bool UserHasJoinedCruxRewardsAndConnectedWallet() {
  return UserHasJoinedCruxRewards() && HasConnectedWallet();
}

bool IsNotificationAdsEnabled() {
  return UserHasJoinedCruxRewards() &&
         GetProfileBooleanPref(prefs::kNotificationsEnabled);
}

int GetMaximumNotificationAdsPerHour() {
  const int ads_per_hour = base::saturated_cast<int>(
      GetProfileInt64Pref(prefs::kMaximumNotificationAdsPerHour));

  return ads_per_hour > 0 ? ads_per_hour : kDefaultNotificationAdsPerHour.Get();
}

bool IsSponsoredAdsEnabled() {
  return GetProfileBooleanPref(prefs::kSponsoredEnabled);
}

bool IsNewTabPageAdsEnabled() {
  return GetProfileBooleanPref(
             ntp_background_images::prefs::kNewTabPageShowBackgroundImage) &&
         IsSponsoredAdsEnabled();
}

}  // namespace crux_ads
