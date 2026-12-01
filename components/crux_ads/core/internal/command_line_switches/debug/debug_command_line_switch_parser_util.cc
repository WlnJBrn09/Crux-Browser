/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/command_line_switches/debug/debug_command_line_switch_parser_util.h"

#include "crux/components/crux_rewards/core/rewards_flags.h"

namespace crux_ads {

bool ParseDebugCommandLineSwitch() {
  return crux_rewards::RewardsFlags::ForCurrentProcess().debug;
}

}  // namespace crux_ads
