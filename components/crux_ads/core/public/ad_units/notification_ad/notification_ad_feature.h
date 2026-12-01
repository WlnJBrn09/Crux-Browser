/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_AD_UNITS_NOTIFICATION_AD_NOTIFICATION_AD_FEATURE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_AD_UNITS_NOTIFICATION_AD_NOTIFICATION_AD_FEATURE_H_

#include "base/feature.h"
#include "base/metrics/field_trial_params.h"
#include "base/time/time.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_ads/core/public/ad_units/notification_ad/notification_ad_constants.h"

static_assert(BUILDFLAG(ENABLE_CRUX_ADS));

namespace crux_ads {

BASE_DECLARE_FEATURE(kNotificationAdFeature);

// Ad notification timeout in seconds. Set to 0 to never time out
inline constexpr base::FeatureParam<base::TimeDelta> kNotificationAdTimeout{
    &kNotificationAdFeature, "notification_ad_timeout",
    kDefaultNotificationAdTimeout};

inline constexpr base::FeatureParam<int> kDefaultNotificationAdsPerHour{
    &kNotificationAdFeature, "default_ads_per_hour",
    kDefaultCruxRewardsNotificationAdsPerHour};

// Set to 0 to never cap.
inline constexpr base::FeatureParam<size_t> kMaximumNotificationAdsPerDay{
    &kNotificationAdFeature, "maximum_ads_per_day", 100};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_AD_UNITS_NOTIFICATION_AD_NOTIFICATION_AD_FEATURE_H_
