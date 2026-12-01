/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_NOTIFICATION_AD_SERVING_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_NOTIFICATION_AD_SERVING_UTIL_H_

namespace base {
class Time;
class TimeDelta;
}  // namespace base

namespace crux_ads {

bool ShouldServeAdsAtRegularIntervals();

void SetServeAdAt(base::Time serve_ad_at);
base::Time ServeAdAt();

base::TimeDelta CalculateDelayBeforeServingAnAd();

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_NOTIFICATION_AD_SERVING_UTIL_H_
