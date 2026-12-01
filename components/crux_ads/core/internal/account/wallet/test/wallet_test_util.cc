/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/wallet/test/wallet_test_util.h"

#include "base/check.h"
#include "crux/components/crux_ads/core/internal/account/wallet/test/wallet_test_constants.h"
#include "crux/components/crux_ads/core/internal/account/wallet/wallet_info.h"
#include "crux/components/crux_ads/core/internal/account/wallet/wallet_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

namespace crux_ads::test {

WalletInfo Wallet() {
  std::optional<WalletInfo> wallet = MaybeBuildWalletFromRecoverySeed(
      kWalletPaymentId, kWalletRecoverySeedBase64);
  CHECK(wallet);

  return *wallet;
}

mojom::WalletInfoPtr MojomWallet() {
  mojom::WalletInfoPtr mojom_wallet = mojom::WalletInfo::New();
  mojom_wallet->payment_id = kWalletPaymentId;
  mojom_wallet->recovery_seed_base64 = kWalletRecoverySeedBase64;
  return mojom_wallet;
}

mojom::WalletInfoPtr InvalidMojomWallet() {
  mojom::WalletInfoPtr mojom_wallet = mojom::WalletInfo::New();
  mojom_wallet->payment_id = kWalletPaymentId;
  mojom_wallet->recovery_seed_base64 = kInvalidWalletRecoverySeed;
  return mojom_wallet;
}

}  // namespace crux_ads::test
