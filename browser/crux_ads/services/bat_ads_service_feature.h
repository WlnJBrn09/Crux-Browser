/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_ADS_SERVICES_BAT_ADS_SERVICE_FEATURE_H_
#define CRUX_BROWSER_CRUX_ADS_SERVICES_BAT_ADS_SERVICE_FEATURE_H_

#include "base/feature.h"
#include "base/metrics/field_trial_params.h"
#include "base/time/time.h"

namespace crux_ads {

BASE_DECLARE_FEATURE(kInProcessCruxAdsService);

inline constexpr base::FeatureParam<base::TimeDelta>
    kCruxAdsServiceStartupDelay{&kInProcessCruxAdsService, "startup_delay",
                                 base::Seconds(0)};

}  // namespace crux_ads

#endif  // CRUX_BROWSER_CRUX_ADS_SERVICES_BAT_ADS_SERVICE_FEATURE_H_
