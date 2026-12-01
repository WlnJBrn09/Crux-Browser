/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PERMISSION_RULES_ADS_PER_HOUR_PERMISSION_RULE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PERMISSION_RULES_ADS_PER_HOUR_PERMISSION_RULE_H_

#include <cstddef>

#include "base/containers/span.h"
#include "base/time/time.h"

namespace crux_ads {

bool HasAdsPerHourPermission(base::span<const base::Time> history, size_t cap);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PERMISSION_RULES_ADS_PER_HOUR_PERMISSION_RULE_H_
