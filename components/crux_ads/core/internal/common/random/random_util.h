/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_RANDOM_RANDOM_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_RANDOM_RANDOM_UTIL_H_

// Jitters a time delta by a random factor in [0.5, 1.5). Used to prevent
// thundering-herd effects when scheduling ads-related timers.

namespace base {
class TimeDelta;
}  // namespace base

namespace crux_ads {

base::TimeDelta RandTimeDeltaWithJitter(base::TimeDelta time_delta);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_RANDOM_RANDOM_UTIL_H_
