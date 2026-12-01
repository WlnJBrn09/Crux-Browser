/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

// Serializes and deserializes a ConditionMatcherMap for storage in a single
// database column string.

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CONDITION_MATCHERS_DATABASE_TABLE_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CONDITION_MATCHERS_DATABASE_TABLE_UTIL_H_

#include <string>

#include "crux/components/crux_ads/core/internal/serving/targeting/condition_matcher/condition_matcher_util.h"

namespace crux_ads::database::table {

std::string ConditionMatchersToString(
    const ConditionMatcherMap& condition_matchers);

ConditionMatcherMap StringToConditionMatchers(const std::string& value);

}  // namespace crux_ads::database::table

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CONDITION_MATCHERS_DATABASE_TABLE_UTIL_H_
