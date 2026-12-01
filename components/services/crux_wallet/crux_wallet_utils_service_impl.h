/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SERVICES_CRUX_WALLET_CRUX_WALLET_UTILS_SERVICE_IMPL_H_
#define CRUX_COMPONENTS_SERVICES_CRUX_WALLET_CRUX_WALLET_UTILS_SERVICE_IMPL_H_

#include "crux/components/services/crux_wallet/public/mojom/crux_wallet_utils_service.mojom.h"
#include "crux/components/services/crux_wallet/public/mojom/zcash_decoder.mojom.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/receiver.h"

namespace crux_wallet {

class CruxWalletUtilsServiceImpl : public mojom::CruxWalletUtilsService {
 public:
  explicit CruxWalletUtilsServiceImpl(
      mojo::PendingReceiver<mojom::CruxWalletUtilsService> receiver);

  ~CruxWalletUtilsServiceImpl() override;

  CruxWalletUtilsServiceImpl(const CruxWalletUtilsServiceImpl&) = delete;
  CruxWalletUtilsServiceImpl& operator=(const CruxWalletUtilsServiceImpl&) =
      delete;

  void CreateZCashDecoderService(
      mojo::PendingReceiver<zcash::mojom::ZCashDecoder> zcash_decoder_receiver)
      override;

 private:
  mojo::Receiver<mojom::CruxWalletUtilsService> receiver_;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_SERVICES_CRUX_WALLET_CRUX_WALLET_UTILS_SERVICE_IMPL_H_
