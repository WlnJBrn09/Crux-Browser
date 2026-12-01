/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINT_REWARDS_REWARDS_SERVER_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINT_REWARDS_REWARDS_SERVER_H_

#include "crux/components/crux_rewards/core/engine/endpoint/rewards/get_prefix_list/get_prefix_list.h"

namespace crux_rewards::internal {
class RewardsEngine;

namespace endpoint {

class RewardsServer {
 public:
  explicit RewardsServer(RewardsEngine& engine);
  ~RewardsServer();

  rewards::GetPrefixList& get_prefix_list() { return get_prefix_list_; }

 private:
  rewards::GetPrefixList get_prefix_list_;
};

}  // namespace endpoint
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINT_REWARDS_REWARDS_SERVER_H_
