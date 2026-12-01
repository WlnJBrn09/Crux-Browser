/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_HISTORY_AD_HISTORY_FEATURE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_HISTORY_AD_HISTORY_FEATURE_H_

#include "base/feature.h"
#include "base/metrics/field_trial_params.h"
#include "base/time/time.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_ADS));

namespace crux_ads {

BASE_DECLARE_FEATURE(kAdHistoryFeature);

inline constexpr base::FeatureParam<base::TimeDelta> kAdHistoryRetentionPeriod{
    &kAdHistoryFeature, "retention_period", base::Days(30)};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_HISTORY_AD_HISTORY_FEATURE_H_
