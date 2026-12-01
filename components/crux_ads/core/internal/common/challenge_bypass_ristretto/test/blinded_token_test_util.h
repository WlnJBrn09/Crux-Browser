/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_TEST_BLINDED_TOKEN_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_TEST_BLINDED_TOKEN_TEST_UTIL_H_

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/blinded_token.h"

namespace crux_ads::cbr::test {

BlindedToken GetBlindedToken();
BlindedToken GetInvalidBlindedToken();
BlindedTokenList GetBlindedTokens();
BlindedTokenList GetInvalidBlindedTokens();

}  // namespace crux_ads::cbr::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_TEST_BLINDED_TOKEN_TEST_UTIL_H_
