/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_REWARDS_REWARDS_UTIL_H_
#define CRUX_BROWSER_CRUX_REWARDS_REWARDS_UTIL_H_

#include "crux/components/crux_rewards/core/rewards_util.h"

class Profile;

namespace crux_rewards {

bool IsSupportedForProfile(
    Profile* profile,
    IsSupportedOptions options = IsSupportedOptions::kNone);

}  // namespace crux_rewards

#endif  // CRUX_BROWSER_CRUX_REWARDS_REWARDS_UTIL_H_
