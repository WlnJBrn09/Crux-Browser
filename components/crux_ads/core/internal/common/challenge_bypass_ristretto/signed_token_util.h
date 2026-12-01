/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_SIGNED_TOKEN_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_SIGNED_TOKEN_UTIL_H_

#include <vector>

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/signed_token.h"
#include "crux/components/challenge_bypass_ristretto/signed_token.h"

namespace crux_ads::cbr {

std::vector<challenge_bypass_ristretto::SignedToken> ToRawSignedTokens(
    const SignedTokenList& signed_tokens);

}  // namespace crux_ads::cbr

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_SIGNED_TOKEN_UTIL_H_
