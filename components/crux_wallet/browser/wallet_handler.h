/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_WALLET_HANDLER_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_WALLET_HANDLER_H_

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/receiver.h"

namespace crux_wallet {

class CruxWalletService;

class WalletHandler : public mojom::WalletHandler {
 public:
  WalletHandler(mojo::PendingReceiver<mojom::WalletHandler> receiver,
                CruxWalletService* wallet_service);

  WalletHandler(const WalletHandler&) = delete;
  WalletHandler& operator=(const WalletHandler&) = delete;
  ~WalletHandler() override;

  // mojom::WalletHandler:
  void GetWalletInfo(GetWalletInfoCallback) override;

 private:
  mojo::Receiver<mojom::WalletHandler> receiver_;

  const raw_ptr<CruxWalletService> crux_wallet_service_ = nullptr;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_WALLET_HANDLER_H_
