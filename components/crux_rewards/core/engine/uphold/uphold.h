/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_UPHOLD_UPHOLD_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_UPHOLD_UPHOLD_H_

#include <string>

#include "base/functional/callback_forward.h"
#include "base/memory/raw_ref.h"
#include "crux/components/crux_rewards/core/engine/endpoint/uphold/uphold_server.h"
#include "crux/components/crux_rewards/core/engine/wallet_provider/wallet_provider.h"
#include "crux/components/crux_rewards/core/mojom/rewards.mojom.h"

namespace crux_rewards::internal {
class RewardsEngine;

namespace uphold {

class Uphold final : public wallet_provider::WalletProvider {
 public:
  explicit Uphold(RewardsEngine& engine);

  const char* WalletType() const override;

  void AssignWalletLinks(mojom::ExternalWallet& external_wallet) override;

  void FetchBalance(
      base::OnceCallback<void(mojom::Result, double)> callback) override;

  std::string GetFeeAddress() const override;

  void CheckEligibility();

 private:
  endpoint::UpholdServer server_;
};

}  // namespace uphold
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_UPHOLD_UPHOLD_H_
