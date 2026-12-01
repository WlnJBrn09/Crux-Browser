// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_user_agent/common/features.h"

namespace crux_user_agent {
namespace features {

BASE_FEATURE(kUseCruxUserAgent,
             base::FEATURE_ENABLED_BY_DEFAULT);

#if BUILDFLAG(IS_IOS)
BASE_FEATURE_PARAM(int,
                   kCruxIOSUserAgentDefault,
                   &kUseCruxUserAgent,
                   "default_user_agent",
                   2);  // CruxIOSUserAgentTypeSuffix
#endif

BASE_FEATURE(kShouldCancelRequestsForUserAgentChange,
             base::FEATURE_DISABLED_BY_DEFAULT);

}  // namespace features
}  // namespace crux_user_agent
