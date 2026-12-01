/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CONTRIBUTION_CONTRIBUTION_EXTERNAL_WALLET_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CONTRIBUTION_CONTRIBUTION_EXTERNAL_WALLET_H_

#include <string>

#include "base/memory/raw_ref.h"
#include "base/memory/weak_ptr.h"
#include "crux/components/crux_rewards/core/engine/rewards_callbacks.h"

namespace crux_rewards::internal {
class RewardsEngine;

namespace contribution {

class ContributionExternalWallet {
 public:
  explicit ContributionExternalWallet(RewardsEngine& engine);

  ~ContributionExternalWallet();

  void Process(const std::string& contribution_id, ResultCallback callback);

  void Retry(mojom::ContributionInfoPtr contribution, ResultCallback callback);

 private:
  void ContributionInfo(ResultCallback callback,
                        mojom::ContributionInfoPtr contribution);

  void OnServerPublisherInfo(const std::string& contribution_id,
                             double amount,
                             mojom::RewardsType type,
                             mojom::ContributionProcessor processor,
                             bool single_publisher,
                             ResultCallback callback,
                             mojom::ServerPublisherInfoPtr info);

  void Completed(bool single_publisher,
                 ResultCallback callback,
                 mojom::Result result);

  const raw_ref<RewardsEngine> engine_;
  base::WeakPtrFactory<ContributionExternalWallet> weak_factory_{this};
};

}  // namespace contribution
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CONTRIBUTION_CONTRIBUTION_EXTERNAL_WALLET_H_
