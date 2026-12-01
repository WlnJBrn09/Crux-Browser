/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_WALLET_WALLET_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_WALLET_WALLET_UTIL_H_

#include <optional>
#include <string>

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

struct WalletInfo;

std::optional<WalletInfo> MaybeBuildWalletFromRecoverySeed(
    const std::string& payment_id,
    const std::string& recovery_seed_base64);

std::optional<WalletInfo> MaybeBuildWalletFromRecoverySeed(
    const mojom::WalletInfo* mojom_wallet);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_WALLET_WALLET_UTIL_H_
