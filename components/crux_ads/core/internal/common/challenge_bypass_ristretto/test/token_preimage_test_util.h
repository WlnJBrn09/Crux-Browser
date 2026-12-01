/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_TEST_TOKEN_PREIMAGE_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_TEST_TOKEN_PREIMAGE_TEST_UTIL_H_

#include <string>
#include <vector>

namespace crux_ads::cbr {

class TokenPreimage;

namespace test {

TokenPreimage GetTokenPreimage();
TokenPreimage GetInvalidTokenPreimage();

const std::vector<std::string>& GetTokenPreimages();

}  // namespace test

}  // namespace crux_ads::cbr

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_CHALLENGE_BYPASS_RISTRETTO_TEST_TOKEN_PREIMAGE_TEST_UTIL_H_
