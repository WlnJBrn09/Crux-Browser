/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_wallet/browser/wallet_handler.h"

#include <utility>

#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/keyring_service.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/common_utils.h"

namespace crux_wallet {

WalletHandler::WalletHandler(
    mojo::PendingReceiver<mojom::WalletHandler> receiver,
    CruxWalletService* wallet_service)
    : receiver_(this, std::move(receiver)),
      crux_wallet_service_(wallet_service) {}

WalletHandler::~WalletHandler() = default;

// TODO(apaymyshev): this is the only method in WalletHandler. Should be merged
// into CruxWalletService.
void WalletHandler::GetWalletInfo(GetWalletInfoCallback callback) {
  if (!crux_wallet_service_) {
    std::move(callback).Run(nullptr);
    return;
  }

  auto* keyring_service = crux_wallet_service_->keyring_service();

  std::move(callback).Run(mojom::WalletInfo::New(
      keyring_service->IsWalletCreatedSync(),   //
      keyring_service->IsLockedSync(),          //
      keyring_service->IsWalletBackedUpSync(),  //
      IsFilecoinLedgerEnabled(),                //
      IsBitcoinEnabled(),                       //
      IsBitcoinImportEnabled(),                 //
      IsBitcoinLedgerEnabled(),                 //
      IsZCashEnabled(),                         //
      IsAnkrBalancesEnabled(),                  //
      IsTransactionSimulationsEnabled(),        //
      IsZCashShieldedTransactionsEnabled(),     //
      IsZCashIronwoodEnabled(),                 //
      IsCardanoEnabled(),                       //
      GetEnabledCoins(),                        //
      IsCardanoDAppSupportEnabled(),            //
      IsPolkadotEnabled(),                      //
      IsPolkadotDAppSupportEnabled(),           //
      IsCardStackUiEnabled()                    //
      ));
}

}  // namespace crux_wallet
