/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/signed_token_test_util.h"

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/challenge_bypass_ristretto_test_constants.h"

namespace crux_ads::cbr::test {

SignedToken GetSignedToken() {
  return SignedToken(kSignedTokenBase64);
}

SignedToken GetInvalidSignedToken() {
  return SignedToken(kInvalidBase64);
}

SignedTokenList GetSignedTokens() {
  return {GetSignedToken()};
}

SignedTokenList GetInvalidSignedTokens() {
  return {GetInvalidSignedToken()};
}

}  // namespace crux_ads::cbr::test
