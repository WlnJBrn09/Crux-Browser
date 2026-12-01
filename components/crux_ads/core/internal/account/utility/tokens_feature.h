/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_TOKENS_FEATURE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_TOKENS_FEATURE_H_

#include "base/feature.h"
#include "base/metrics/field_trial_params.h"

namespace crux_ads {

BASE_DECLARE_FEATURE(kAccountTokensFeature);

inline constexpr base::FeatureParam<size_t> kMinConfirmationTokens{
    &kAccountTokensFeature, "minimum_confirmation_tokens", 20};

inline constexpr base::FeatureParam<size_t> kMaxConfirmationTokens{
    &kAccountTokensFeature, "maximum_confirmation_tokens", 50};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_TOKENS_FEATURE_H_
