/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_rewards/core/features.h"

namespace crux_rewards::features {

#if BUILDFLAG(IS_ANDROID)
#if defined(ARCH_CPU_X86_FAMILY) && defined(OFFICIAL_BUILD)
BASE_FEATURE(kCruxRewards, base::FEATURE_DISABLED_BY_DEFAULT);
#else
BASE_FEATURE(kCruxRewards, base::FEATURE_ENABLED_BY_DEFAULT);
#endif
#endif  // BUILDFLAG(IS_ANDROID)

BASE_FEATURE(kVerboseLoggingFeature,
             "CruxRewardsVerboseLogging",
             base::FEATURE_DISABLED_BY_DEFAULT);

BASE_FEATURE(kAllowUnsupportedWalletProvidersFeature,
             "CruxRewardsAllowUnsupportedWalletProviders",
             base::FEATURE_DISABLED_BY_DEFAULT);

BASE_FEATURE(kAllowSelfCustodyProvidersFeature,
             "CruxRewardsAllowSelfCustodyProviders",
             base::FEATURE_ENABLED_BY_DEFAULT);

BASE_FEATURE(kAnimatedBackgroundFeature,
             "CruxRewardsAnimatedBackground",
             base::FEATURE_DISABLED_BY_DEFAULT);

BASE_FEATURE(kPlatformCreatorDetectionFeature,
             "CruxRewardsPlatformCreatorDetection",
#if BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_IOS)
             base::FEATURE_DISABLED_BY_DEFAULT
#else
             base::FEATURE_ENABLED_BY_DEFAULT
#endif
);

}  // namespace crux_rewards::features
