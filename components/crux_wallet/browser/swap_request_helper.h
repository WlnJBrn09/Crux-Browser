/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_SWAP_REQUEST_HELPER_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_SWAP_REQUEST_HELPER_H_

#include <optional>
#include <string>

#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"

namespace crux_wallet {

namespace jupiter {
std::optional<std::string> EncodeTransactionParams(
    const mojom::JupiterTransactionParams& params);
}  // namespace jupiter

namespace gate3 {
// Encode swap quote parameters into JSON format for Gate3 API quote requests.
// Return the encoded JSON string on success, or std::nullopt if encoding
// fails.
//
// See https://gate3.bsg.brave.com/docs for the underlying request format.
std::optional<std::string> EncodeQuoteParams(mojom::SwapQuoteParamsPtr params);

// Encode swap status parameters into JSON format for Gate3 API status requests.
// Return the encoded JSON string on success, or std::nullopt if encoding
// fails.
//
// See https://gate3.bsg.brave.com/docs for the underlying request format.
std::optional<std::string> EncodeStatusParams(
    mojom::Gate3SwapStatusParamsPtr params);
}  // namespace gate3

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_SWAP_REQUEST_HELPER_H_
