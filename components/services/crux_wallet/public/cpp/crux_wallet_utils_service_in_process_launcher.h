/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SERVICES_CRUX_WALLET_PUBLIC_CPP_CRUX_WALLET_UTILS_SERVICE_IN_PROCESS_LAUNCHER_H_
#define CRUX_COMPONENTS_SERVICES_CRUX_WALLET_PUBLIC_CPP_CRUX_WALLET_UTILS_SERVICE_IN_PROCESS_LAUNCHER_H_

#include "crux/components/services/crux_wallet/public/mojom/crux_wallet_utils_service.mojom.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"

namespace crux_wallet {

void LaunchInProcessCruxWalletUtilsService(
    mojo::PendingReceiver<mojom::CruxWalletUtilsService> receiver);

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_SERVICES_CRUX_WALLET_PUBLIC_CPP_CRUX_WALLET_UTILS_SERVICE_IN_PROCESS_LAUNCHER_H_
