/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_BITCOIN_BITCOIN_TASK_UTILS_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_BITCOIN_BITCOIN_TASK_UTILS_H_

#include "crux/components/crux_wallet/browser/bitcoin/bitcoin_rpc_responses.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"

namespace crux_wallet {

void UpdateBalance(mojom::BitcoinBalancePtr& balance,
                   const bitcoin_rpc::AddressStats& address_stats);

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_BITCOIN_BITCOIN_TASK_UTILS_H_
