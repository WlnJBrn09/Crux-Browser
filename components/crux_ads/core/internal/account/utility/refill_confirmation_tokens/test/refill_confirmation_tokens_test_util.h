/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REFILL_CONFIRMATION_TOKENS_TEST_REFILL_CONFIRMATION_TOKENS_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REFILL_CONFIRMATION_TOKENS_TEST_REFILL_CONFIRMATION_TOKENS_TEST_UTIL_H_

#include <string>

namespace crux_ads::test {

std::string BuildRequestSignedTokensUrlResponseBody();
std::string BuildGetSignedTokensUrlResponseBody();

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REFILL_CONFIRMATION_TOKENS_TEST_REFILL_CONFIRMATION_TOKENS_TEST_UTIL_H_
