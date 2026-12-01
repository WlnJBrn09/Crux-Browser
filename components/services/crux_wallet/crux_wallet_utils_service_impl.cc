/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/services/crux_wallet/crux_wallet_utils_service_impl.h"

#include <memory>
#include <utility>

#include "crux/components/services/crux_wallet/zcash/zcash_decoder.h"
#include "mojo/public/cpp/bindings/self_owned_receiver.h"

namespace crux_wallet {

CruxWalletUtilsServiceImpl::CruxWalletUtilsServiceImpl(
    mojo::PendingReceiver<mojom::CruxWalletUtilsService> receiver)
    : receiver_(this, std::move(receiver)) {}

CruxWalletUtilsServiceImpl::~CruxWalletUtilsServiceImpl() = default;

void CruxWalletUtilsServiceImpl::CreateZCashDecoderService(
    mojo::PendingReceiver<zcash::mojom::ZCashDecoder> zcash_decoder_receiver) {
  mojo::MakeSelfOwnedReceiver(std::make_unique<ZCashDecoder>(),
                              std::move(zcash_decoder_receiver));
}

}  // namespace crux_wallet
