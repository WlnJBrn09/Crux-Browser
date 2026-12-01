/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CREDENTIALS_CREDENTIALS_UTIL_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CREDENTIALS_CREDENTIALS_UTIL_H_

#include <optional>
#include <string>
#include <vector>

#include "base/types/expected.h"
#include "base/values.h"
#include "crux/components/crux_rewards/core/engine/credentials/credentials_redeem.h"
#include "crux/components/crux_rewards/core/mojom/rewards.mojom.h"
#include "crux/components/challenge_bypass_ristretto/blinded_token.h"
#include "crux/components/challenge_bypass_ristretto/token.h"

using challenge_bypass_ristretto::BlindedToken;
using challenge_bypass_ristretto::Token;

namespace crux_rewards::internal {

class RewardsEngine;

namespace credential {

std::vector<Token> GenerateCreds(const int count);

std::string GetCredsJSON(const std::vector<Token>& creds);

std::vector<BlindedToken> GenerateBlindCreds(const std::vector<Token>& tokens);

std::string GetBlindedCredsJSON(const std::vector<BlindedToken>& blinded);

std::optional<base::ListValue> ParseStringToBaseList(
    const std::string& string_list);

base::expected<std::vector<std::string>, std::string> UnBlindCreds(
    const mojom::CredsBatch& creds);

std::vector<std::string> UnBlindCredsMock(const mojom::CredsBatch& creds);

std::string ConvertRewardTypeToString(const mojom::RewardsType type);

base::ListValue GenerateCredentials(
    RewardsEngine& engine,
    const std::vector<mojom::UnblindedToken>& token_list,
    const std::string& body);

std::optional<base::DictValue> GenerateSuggestion(
    const std::string& token_value,
    const std::string& public_key,
    const std::string& suggestion_encoded);

base::DictValue GenerateSuggestionMock(const std::string& token_value,
                                       const std::string& public_key,
                                       const std::string& suggestion_encoded);

}  // namespace credential
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CREDENTIALS_CREDENTIALS_UTIL_H_
