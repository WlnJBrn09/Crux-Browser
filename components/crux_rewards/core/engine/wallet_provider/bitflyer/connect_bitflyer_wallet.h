/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_WALLET_PROVIDER_BITFLYER_CONNECT_BITFLYER_WALLET_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_WALLET_PROVIDER_BITFLYER_CONNECT_BITFLYER_WALLET_H_

#include <string>

#include "base/containers/flat_map.h"
#include "crux/components/crux_rewards/core/engine/endpoint/bitflyer/bitflyer_server.h"
#include "crux/components/crux_rewards/core/engine/rewards_callbacks.h"
#include "crux/components/crux_rewards/core/engine/wallet_provider/connect_external_wallet.h"

namespace crux_rewards::internal {
class RewardsEngine;

namespace bitflyer {

class ConnectBitFlyerWallet : public wallet_provider::ConnectExternalWallet {
 public:
  explicit ConnectBitFlyerWallet(RewardsEngine& engine);

  ~ConnectBitFlyerWallet() override;

 private:
  const char* WalletType() const override;

  std::string GetOAuthLoginURL() const override;

  void Authorize(ConnectExternalWalletCallback callback) override;

  void OnAuthorize(ConnectExternalWalletCallback,
                   mojom::Result,
                   std::string&& token,
                   std::string&& address,
                   std::string&& linking_info) const;

  endpoint::BitflyerServer bitflyer_server_;
};

}  // namespace bitflyer
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_WALLET_PROVIDER_BITFLYER_CONNECT_BITFLYER_WALLET_H_
