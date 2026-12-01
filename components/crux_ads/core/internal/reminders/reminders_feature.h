/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_REMINDERS_REMINDERS_FEATURE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_REMINDERS_REMINDERS_FEATURE_H_

#include "base/feature.h"
#include "base/metrics/field_trial_params.h"

namespace crux_ads {

BASE_DECLARE_FEATURE(kRemindersFeature);

inline constexpr base::FeatureParam<size_t> kRemindUserIfClickingTheSameAdAfter{
    &kRemindersFeature, "remind_user_if_clicking_the_same_ad_after", 3};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_REMINDERS_REMINDERS_FEATURE_H_
