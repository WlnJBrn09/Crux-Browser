/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_WALLET_PROVIDER_SOLANA_SOLANA_WALLET_PROVIDER_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_WALLET_PROVIDER_SOLANA_SOLANA_WALLET_PROVIDER_H_

#include <string>

#include "base/memory/weak_ptr.h"
#include "base/timer/timer.h"
#include "crux/components/crux_rewards/core/engine/endpoints/crux/post_challenges.h"
#include "crux/components/crux_rewards/core/engine/rewards_engine_helper.h"
#include "crux/components/crux_rewards/core/engine/wallet_provider/wallet_provider.h"

namespace crux_rewards::internal {

class SolanaWalletProvider : public RewardsEngineHelper,
                             public WithHelperKey<SolanaWalletProvider>,
                             public wallet_provider::WalletProvider {
 public:
  explicit SolanaWalletProvider(RewardsEngine& engine);
  ~SolanaWalletProvider() override;

  const char* WalletType() const override;

  void AssignWalletLinks(mojom::ExternalWallet& external_wallet) override;

  void FetchBalance(
      base::OnceCallback<void(mojom::Result, double)> callback) override;

  void BeginLogin(BeginExternalWalletLoginCallback callback) override;

  std::string GetFeeAddress() const override;

  void OnWalletLinked(const std::string& address) override;

  void PollWalletStatus();

 private:
  void OnPostChallengesResponse(BeginExternalWalletLoginCallback callback,
                                endpoints::PostChallenges::Result result);

  void OnAccountBalanceFetched(
      base::OnceCallback<void(mojom::Result, double)> callback,
      mojom::SolanaAccountBalancePtr balance);

  void OnPollingTimeout();

  base::RepeatingTimer polling_timer_;
  base::OneShotTimer polling_timeout_;
  base::WeakPtrFactory<SolanaWalletProvider> weak_factory_{this};
};

}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_WALLET_PROVIDER_SOLANA_SOLANA_WALLET_PROVIDER_H_
