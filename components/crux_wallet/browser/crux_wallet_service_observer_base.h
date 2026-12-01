/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_SERVICE_OBSERVER_BASE_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_SERVICE_OBSERVER_BASE_H_

#include <string>
#include <vector>

#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"

namespace crux_wallet {

class CruxWalletServiceObserverBase
    : public mojom::CruxWalletServiceObserver {
  void OnDefaultEthereumWalletChanged(mojom::DefaultWallet wallet) override {}
  void OnDefaultSolanaWalletChanged(mojom::DefaultWallet wallet) override {}
  void OnDefaultCardanoWalletChanged(mojom::DefaultWallet wallet) override {}
  void OnDefaultBaseCurrencyChanged(const std::string& currency) override {}
  void OnNetworkListChanged() override {}
  void OnDiscoverAssetsStarted() override {}
  void OnDiscoverAssetsCompleted(
      std::vector<mojom::BlockchainTokenPtr> discovered_assets) override {}
  void OnResetWallet() override {}
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_SERVICE_OBSERVER_BASE_H_
