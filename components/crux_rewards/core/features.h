/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_FEATURES_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_FEATURES_H_

#include "base/feature_list.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "build/build_config.h"

namespace crux_rewards::features {

#if BUILDFLAG(IS_ANDROID)
BASE_DECLARE_FEATURE(kCruxRewards);
#endif  // BUILDFLAG(IS_ANDROID)

BASE_DECLARE_FEATURE(kVerboseLoggingFeature);

BASE_DECLARE_FEATURE(kAllowUnsupportedWalletProvidersFeature);

BASE_DECLARE_FEATURE(kAllowSelfCustodyProvidersFeature);

BASE_DECLARE_FEATURE(kAnimatedBackgroundFeature);

BASE_DECLARE_FEATURE(kPlatformCreatorDetectionFeature);

}  // namespace crux_rewards::features

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_FEATURES_H_
