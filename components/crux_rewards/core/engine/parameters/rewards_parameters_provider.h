/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_PARAMETERS_REWARDS_PARAMETERS_PROVIDER_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_PARAMETERS_REWARDS_PARAMETERS_PROVIDER_H_

#include <utility>
#include <vector>

#include "base/memory/weak_ptr.h"
#include "base/time/time.h"
#include "base/timer/timer.h"
#include "base/values.h"
#include "crux/components/crux_rewards/core/engine/endpoints/crux/get_parameters.h"
#include "crux/components/crux_rewards/core/engine/rewards_engine_helper.h"

namespace crux_rewards::internal {

// Responsible for fetching and caching the data returned from the Rewards
// parameters endpoint, which provides global server-side configuration info.
class RewardsParametersProvider
    : public RewardsEngineHelper,
      public WithHelperKey<RewardsParametersProvider> {
 public:
  explicit RewardsParametersProvider(RewardsEngine& engine);
  ~RewardsParametersProvider() override;

  // Begins updating the locally-cached parameters data in the background.
  void StartAutoUpdate();

  // Returns locally-cached parameters. An empty ptr will be returned if cached
  // values do not exist.
  mojom::RewardsParametersPtr GetCachedParameters();

  using GetParametersCallback =
      base::OnceCallback<void(mojom::RewardsParametersPtr)>;

  // Returns the current parameter values. Fetches parameters from the Rewards
  // backend if no locally-cached data exists.
  void GetParameters(GetParametersCallback callback);

  // Converts a base::DictValue into RewardsParameters. Returns an empty ptr
  // if the value cannot be converted.
  static mojom::RewardsParametersPtr DictToParameters(
      const base::DictValue& dict);

 private:
  void Fetch(GetParametersCallback callback);

  void OnEndpointResult(endpoints::GetParameters::Result&& result);

  void RunCallbacks(mojom::RewardsParametersPtr parameters);

  void SetRefreshTimer(base::TimeDelta delay);

  void StoreParameters(const mojom::RewardsParameters& parameters);

  base::OneShotTimer refresh_timer_;
  std::vector<GetParametersCallback> callbacks_;
  base::WeakPtrFactory<RewardsParametersProvider> weak_factory_{this};
};

}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_PARAMETERS_REWARDS_PARAMETERS_PROVIDER_H_
