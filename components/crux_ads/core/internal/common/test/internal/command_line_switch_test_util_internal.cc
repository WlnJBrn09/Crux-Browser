/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/test/internal/command_line_switch_test_util_internal.h"

#include "crux/components/crux_rewards/core/rewards_flags.h"

namespace crux_ads::test {

void SimulateCommandLineSwitches() {
  crux_rewards::RewardsFlags::SetForceParsingForTesting(true);
}

void ResetCommandLineSwitches() {
  crux_rewards::RewardsFlags::SetForceParsingForTesting(false);
}

std::optional<bool>& DidAppendCommandLineSwitches() {
  static std::optional<bool> did_append;
  return did_append;
}

}  // namespace crux_ads::test
