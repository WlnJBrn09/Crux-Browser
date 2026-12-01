/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_ELIGIBLE_ADS_ELIGIBLE_ADS_FEATURE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_ELIGIBLE_ADS_ELIGIBLE_ADS_FEATURE_H_

#include "base/feature.h"
#include "base/metrics/field_trial_params.h"

namespace crux_ads {

BASE_DECLARE_FEATURE(kEligibleAdFeature);

inline constexpr base::FeatureParam<int> kSiteHistoryMaxCount{
    &kEligibleAdFeature, "site_history_max_count", 5'000};

inline constexpr base::FeatureParam<int> kSiteHistoryRecentDayRange{
    &kEligibleAdFeature, "site_history_recent_day_range", 180};

inline constexpr base::FeatureParam<bool> kShouldRoundRobin{
    &kEligibleAdFeature, "should_round_robin", true};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_ELIGIBLE_ADS_ELIGIBLE_ADS_FEATURE_H_
