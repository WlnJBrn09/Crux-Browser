/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ETH_ABI_DECODER_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ETH_ABI_DECODER_H_

#include <optional>

#include "base/values.h"
#include "crux/components/crux_wallet/common/eth_abi_utils.h"

namespace crux_wallet {

std::optional<base::ListValue> ABIDecode(const eth_abi::Type& type,
                                         base::span<const uint8_t> input);

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ETH_ABI_DECODER_H_
