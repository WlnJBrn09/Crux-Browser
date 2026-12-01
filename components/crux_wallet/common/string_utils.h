/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_COMMON_STRING_UTILS_H_
#define CRUX_COMPONENTS_CRUX_WALLET_COMMON_STRING_UTILS_H_

#include <optional>
#include <string>
#include <string_view>

#include "crux/components/crux_wallet/common/crux_wallet_types.h"

namespace crux_wallet {

// Takes a base-10 string as input and converts it to a uint256_t
std::optional<uint256_t> Base10ValueToUint256(std::string_view input);
std::optional<int256_t> Base10ValueToInt256(std::string_view input);

// Takes a uint256_t as input and converts it to a base-10 string
std::string Uint256ValueToBase10(uint256_t input);

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_COMMON_STRING_UTILS_H_
