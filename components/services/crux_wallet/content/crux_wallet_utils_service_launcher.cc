/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/services/crux_wallet/content/crux_wallet_utils_service_launcher.h"

#include <utility>

#include "components/grit/crux_components_strings.h"
#include "content/public/browser/service_process_host.h"

namespace crux_wallet {

void LaunchCruxWalletUtilsService(
    mojo::PendingReceiver<mojom::CruxWalletUtilsService> receiver) {
  content::ServiceProcessHost::Launch(
      std::move(receiver),
      content::ServiceProcessHost::Options()
          .WithDisplayName(IDS_CRUX_WALLET_UTILITY_PROCESS_WALLET_UTILS_NAME)
          .Pass());
}

}  // namespace crux_wallet
