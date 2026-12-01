/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_WALLET_WALLET_BALANCE_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_WALLET_WALLET_BALANCE_H_

#include <string>

#include "base/memory/raw_ref.h"
#include "crux/components/crux_rewards/core/engine/rewards_callbacks.h"
#include "crux/components/crux_rewards/core/mojom/rewards_engine_internal.mojom.h"

namespace crux_rewards::internal {
class RewardsEngine;

namespace wallet {

class WalletBalance {
 public:
  explicit WalletBalance(RewardsEngine& engine);
  ~WalletBalance();

  void Fetch(FetchBalanceCallback callback);

 private:
  void OnFetchExternalWalletBalance(const std::string& wallet_type,
                                    mojom::BalancePtr balance_ptr,
                                    FetchBalanceCallback callback,
                                    mojom::Result result,
                                    double balance);

  const raw_ref<RewardsEngine> engine_;
};

}  // namespace wallet
}  // namespace crux_rewards::internal
#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_WALLET_WALLET_BALANCE_H_
