/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_BLINDED_TOKEN_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_BLINDED_TOKEN_UTIL_H_

#include <vector>

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/blinded_token.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/token.h"
#include "crux/components/challenge_bypass_ristretto/blinded_token.h"

namespace crux_ads::cbr {

BlindedTokenList BlindTokens(const TokenList& tokens);

std::vector<challenge_bypass_ristretto::BlindedToken> ToRawBlindedTokens(
    const BlindedTokenList& blinded_tokens);

}  // namespace crux_ads::cbr

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_BLINDED_TOKEN_UTIL_H_
