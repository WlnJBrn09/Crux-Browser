/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_UPHOLD_UPHOLD_CAPABILITIES_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_UPHOLD_UPHOLD_CAPABILITIES_H_

#include <optional>

namespace crux_rewards::internal {
namespace uphold {

struct Capabilities {
  std::optional<bool> can_receive;
  std::optional<bool> can_send;
};

}  // namespace uphold
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_UPHOLD_UPHOLD_CAPABILITIES_H_
