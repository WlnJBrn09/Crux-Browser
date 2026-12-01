/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_CONVERSIONS_ATTEMPTED_AD_EVENT_KEY_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_CONVERSIONS_ATTEMPTED_AD_EVENT_KEY_H_

#include <string>
#include <tuple>

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-shared.h"

namespace base {
class Time;
}  // namespace base

namespace crux_ads {

// Identifies an ad event by placement ID, confirmation type, and creation
// time, so a repeat conversion check cannot convert the same one twice.
using AttemptedAdEventKey = std::tuple<std::string /*placement_id*/,
                                       mojom::ConfirmationType,
                                       base::Time /*created_at*/>;

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_CONVERSIONS_ATTEMPTED_AD_EVENT_KEY_H_
