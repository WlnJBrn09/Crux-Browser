/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SERVICES_CRUX_WALLET_PUBLIC_CPP_CRUX_WALLET_UTILS_SERVICE_H_
#define CRUX_COMPONENTS_SERVICES_CRUX_WALLET_PUBLIC_CPP_CRUX_WALLET_UTILS_SERVICE_H_

#include "base/auto_reset.h"
#include "crux/components/services/crux_wallet/public/mojom/crux_wallet_utils_service.mojom.h"
#include "mojo/public/cpp/bindings/remote.h"

namespace crux_wallet {

/**
 * Launches and communicates mojom::CruxWalletUtilsService in separate process.
 */
class CruxWalletUtilsService {
 public:
  CruxWalletUtilsService();
  ~CruxWalletUtilsService();
  CruxWalletUtilsService(const CruxWalletUtilsService&) = delete;
  CruxWalletUtilsService& operator=(const CruxWalletUtilsService&) = delete;

  // Creates decoder in crux wallet utils process and provides handles.
  void CreateZCashDecoder(
      mojo::PendingReceiver<zcash::mojom::ZCashDecoder> receiver);

  static CruxWalletUtilsService* GetInstance();

  static base::AutoReset<bool> ScopedInProcessServiceForTesting();

 private:
  void MaybeLaunchService();

  mojo::Remote<mojom::CruxWalletUtilsService> crux_wallet_utils_service_;

  base::WeakPtrFactory<CruxWalletUtilsService> weak_ptr_factory_{this};
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_SERVICES_CRUX_WALLET_PUBLIC_CPP_CRUX_WALLET_UTILS_SERVICE_H_
