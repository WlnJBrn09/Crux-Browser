/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_RLP_ENCODE_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_RLP_ENCODE_H_

#include <vector>

#include "base/values.h"
#include "crux/components/crux_wallet/common/crux_wallet_types.h"

namespace crux_wallet {

// Converts a uint256_t value into a blob value type
base::Value::BlobStorage RLPUint256ToBlob(uint256_t input);

// Recursive Length Prefix (RLP) encoding of base::Values consisting of string,
// blob, or int data
// https://ethereum.org/en/developers/docs/data-structures-and-encoding/rlp/
std::vector<uint8_t> RLPEncode(const base::Value& val);
std::vector<uint8_t> RLPEncode(const base::ListValue& val);

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_RLP_ENCODE_H_
