/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SERVICES_CRUX_WALLET_CONTENT_CRUX_WALLET_UTILS_SERVICE_LAUNCHER_H_
#define CRUX_COMPONENTS_SERVICES_CRUX_WALLET_CONTENT_CRUX_WALLET_UTILS_SERVICE_LAUNCHER_H_

#include "mojo/public/cpp/bindings/pending_receiver.h"

#include "crux/components/services/crux_wallet/public/mojom/crux_wallet_utils_service.mojom.h"

namespace crux_wallet {

void LaunchCruxWalletUtilsService(
    mojo::PendingReceiver<mojom::CruxWalletUtilsService> receiver);

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_SERVICES_CRUX_WALLET_CONTENT_CRUX_WALLET_UTILS_SERVICE_LAUNCHER_H_
