/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CREDENTIALS_CREDENTIALS_REDEEM_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CREDENTIALS_CREDENTIALS_REDEEM_H_

#include <string>
#include <vector>

#include "crux/components/crux_rewards/core/mojom/rewards.mojom.h"
#include "crux/components/crux_rewards/core/mojom/rewards_engine_internal.mojom.h"

namespace crux_rewards::internal {
namespace credential {

struct CredentialsRedeem {
  CredentialsRedeem();
  CredentialsRedeem(const CredentialsRedeem& info);
  ~CredentialsRedeem();

  std::string publisher_key;
  mojom::RewardsType type;
  mojom::ContributionProcessor processor;
  std::vector<mojom::UnblindedToken> token_list;
  std::string order_id;
  std::string contribution_id;
};

}  // namespace credential
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CREDENTIALS_CREDENTIALS_REDEEM_H_
