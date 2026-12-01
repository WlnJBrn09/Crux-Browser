/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_TOKENS_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_TOKENS_UTIL_H_

#include <optional>

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/blinded_token.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/signed_token.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/token.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/unblinded_token.h"

namespace base {
class DictValue;
}  // namespace base

namespace crux_ads {

namespace cbr {
class PublicKey;
}  // namespace cbr

std::optional<cbr::PublicKey> ParsePublicKey(const base::DictValue& dict);

std::optional<cbr::SignedTokenList> ParseSignedTokens(
    const base::DictValue& dict);

std::optional<cbr::UnblindedTokenList> ParseVerifyAndUnblindTokens(
    const base::DictValue& dict,
    const cbr::TokenList& tokens,
    const cbr::BlindedTokenList& blinded_tokens,
    const cbr::PublicKey& public_key);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_TOKENS_UTIL_H_
