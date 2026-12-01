/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_SUBDIVISION_SUBDIVISION_FEATURE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_SUBDIVISION_SUBDIVISION_FEATURE_H_

#include "base/feature.h"
#include "base/metrics/field_trial_params.h"
#include "base/time/time.h"

namespace crux_ads {

BASE_DECLARE_FEATURE(kSubdivisionFeature);

inline constexpr base::FeatureParam<base::TimeDelta> kFetchSubdivisionAfter{
    &kSubdivisionFeature, "fetch_after", base::Days(1)};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_SUBDIVISION_SUBDIVISION_FEATURE_H_
