/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CREDENTIALS_CREDENTIALS_COMMON_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CREDENTIALS_CREDENTIALS_COMMON_H_

#include <stdint.h>

#include <string>
#include <vector>

#include "base/memory/raw_ref.h"
#include "base/memory/weak_ptr.h"
#include "crux/components/crux_rewards/core/engine/credentials/credentials.h"
#include "crux/components/crux_rewards/core/engine/rewards_callbacks.h"
#include "crux/components/crux_rewards/core/mojom/rewards_engine_internal.mojom.h"

namespace crux_rewards::internal {
class RewardsEngine;

namespace credential {

class CredentialsCommon {
 public:
  explicit CredentialsCommon(RewardsEngine& engine);
  ~CredentialsCommon();

  void GetBlindedCreds(const CredentialsTrigger& trigger,
                       ResultCallback callback);

  void SaveUnblindedCreds(
      uint64_t expires_at,
      double token_value,
      const mojom::CredsBatch& creds,
      const std::vector<std::string>& unblinded_encoded_creds,
      const CredentialsTrigger& trigger,
      ResultCallback callback);

 private:
  void BlindedCredsSaved(ResultCallback callback, mojom::Result result);

  void OnSaveUnblindedCreds(ResultCallback callback,
                            const CredentialsTrigger& trigger,
                            mojom::Result result);

  const raw_ref<RewardsEngine> engine_;
  base::WeakPtrFactory<CredentialsCommon> weak_factory_{this};
};

}  // namespace credential
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CREDENTIALS_CREDENTIALS_COMMON_H_
