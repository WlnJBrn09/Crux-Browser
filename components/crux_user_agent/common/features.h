// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_USER_AGENT_COMMON_FEATURES_H_
#define CRUX_COMPONENTS_CRUX_USER_AGENT_COMMON_FEATURES_H_

#include "base/component_export.h"
#include "base/feature_list.h"
#include "base/metrics/field_trial_params.h"

namespace crux_user_agent {
namespace features {

COMPONENT_EXPORT(CRUX_USER_AGENT_COMMON)
BASE_DECLARE_FEATURE(kUseCruxUserAgent);

#if BUILDFLAG(IS_IOS)
BASE_DECLARE_FEATURE_PARAM(int, kCruxIOSUserAgentDefault);
#endif

BASE_DECLARE_FEATURE(kShouldCancelRequestsForUserAgentChange);

}  // namespace features
}  // namespace crux_user_agent

#endif  // CRUX_COMPONENTS_CRUX_USER_AGENT_COMMON_FEATURES_H_
