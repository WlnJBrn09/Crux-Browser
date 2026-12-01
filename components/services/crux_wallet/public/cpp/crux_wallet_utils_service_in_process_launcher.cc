/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/services/crux_wallet/public/cpp/crux_wallet_utils_service_in_process_launcher.h"

#include <memory>
#include <utility>

#include "crux/components/services/crux_wallet/crux_wallet_utils_service_impl.h"
#include "mojo/public/cpp/bindings/self_owned_receiver.h"

namespace crux_wallet {

void LaunchInProcessCruxWalletUtilsService(
    mojo::PendingReceiver<mojom::CruxWalletUtilsService> receiver) {
  mojo::MakeSelfOwnedReceiver(
      std::make_unique<CruxWalletUtilsServiceImpl>(
          mojo::PendingReceiver<mojom::CruxWalletUtilsService>()),
      std::move(receiver));
}

}  // namespace crux_wallet
