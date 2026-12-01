/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CONSTANTS_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CONSTANTS_H_

#include "base/time/time.h"

namespace crux_rewards::internal {
namespace constant {

inline constexpr char kClearFavicon[] = "clear";

inline constexpr char kIgnorePublisherBlob[] = "ignore";

inline constexpr uint64_t kReconcileInterval =
    30 * base::Time::kHoursPerDay * base::Time::kSecondsPerHour;

inline constexpr uint64_t kPromotionRefreshInterval =
    base::Time::kHoursPerDay * base::Time::kSecondsPerHour;

inline constexpr uint64_t kPendingContributionExpirationInterval =
    90 * base::Time::kHoursPerDay * base::Time::kSecondsPerHour;

inline constexpr double kVotePrice = 0.25;

inline constexpr int kMinVisitTime = 8;

}  // namespace constant
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CONSTANTS_H_
