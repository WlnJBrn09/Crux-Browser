/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/command_line_switches/environment/environment_command_line_switch_parser_util.h"

#include <utility>

#include "base/notreached.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "crux/components/crux_rewards/core/rewards_flags.h"

namespace crux_ads {

std::optional<mojom::EnvironmentType> ParseEnvironmentCommandLineSwitch() {
  const crux_rewards::RewardsFlags& rewards_flags =
      crux_rewards::RewardsFlags::ForCurrentProcess();
  if (!rewards_flags.environment) {
    return std::nullopt;
  }

  switch (*rewards_flags.environment) {
    case crux_rewards::RewardsFlags::Environment::kDevelopment:
    case crux_rewards::RewardsFlags::Environment::kStaging: {
      return mojom::EnvironmentType::kStaging;
    }

    case crux_rewards::RewardsFlags::Environment::kProduction: {
      return mojom::EnvironmentType::kProduction;
    }
  }

  NOTREACHED() << "Unexpected value for Environment: "
               << std::to_underlying(*rewards_flags.environment);
}

}  // namespace crux_ads
