// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_WALLET_COMMON_SWITCHES_H_
#define CRUX_COMPONENTS_CRUX_WALLET_COMMON_SWITCHES_H_

namespace crux_wallet::switches {

// Ratios service dev URL
inline constexpr char kAssetRatioDevUrl[] = "asset-ratio-dev-url";
inline constexpr char kMeldAssetRatioDevUrl[] = "meld-asset-ratio-dev-url";

// ZCash mainnet rpc endpoint.
inline constexpr char kZCashMainnetRpcUrl[] = "zcash-mainnet-rpc-url";

// ZCash testnet rpc endpoint.
inline constexpr char kZCashTestnetRpcUrl[] = "zcash-testnet-rpc-url";

// Cardano mainnet rpc endpoint.
inline constexpr char kCardanoMainnetRpcUrl[] = "cardano-mainnet-rpc-url";

// Cardano testnet rpc endpoint.
inline constexpr char kCardanoTestnetRpcUrl[] = "cardano-testnet-rpc-url";

// Polkadot mainnet rpc endpoint.
inline constexpr char kPolkadotMainnetRpcUrl[] = "polkadot-mainnet-rpc-url";

// Polkadot Asset Hub mainnet rpc endpoint.
inline constexpr char kPolkadotMainnetAssetHubRpcUrl[] =
    "polkadot-mainnet-asset-hub-rpc-url";

// Polkadot testnet rpc endpoint.
inline constexpr char kPolkadotTestnetRpcUrl[] = "polkadot-testnet-rpc-url";

// Polkadot Asset Hub testnet rpc endpoint.
inline constexpr char kPolkadotTestnetAssetHubRpcUrl[] =
    "polkadot-testnet-asset-hub-rpc-url";

// Polkadot Paseo Asset Hub testnet rpc endpoint.
inline constexpr char kPolkadotPaseoAssetHubRpcUrl[] =
    "polkadot-paseo-asset-hub-rpc-url";

// Cardano mainnet rpc project id.
inline constexpr char kCardanoMainnetProjectId[] = "cardano-mainnet-project-id";

// Cardano testnet rpc project id.
inline constexpr char kCardanoTestnetProjectId[] = "cardano-testnet-project-id";

}  // namespace crux_wallet::switches

#endif  // CRUX_COMPONENTS_CRUX_WALLET_COMMON_SWITCHES_H_
