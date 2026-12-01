/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_BROWSER_FEATURES_H_
#define CRUX_BROWSER_CRUX_BROWSER_FEATURES_H_

#include <string>

#include "base/feature_list.h"
#include "base/metrics/field_trial_params.h"

namespace features {

BASE_DECLARE_FEATURE(kCruxNewTabPageRefreshEnabled);
BASE_DECLARE_FEATURE(kCruxCleanupSessionCookiesOnSessionRestore);
BASE_DECLARE_FEATURE(kCruxCopyCleanLinkByDefault);
BASE_DECLARE_FEATURE(kCruxCopyCleanLinkFromJs);
BASE_DECLARE_FEATURE(kCruxOverrideDownloadDangerLevel);
BASE_DECLARE_FEATURE(kCruxRoundedCornersByDefault);
BASE_DECLARE_FEATURE(kCruxDayZeroExperiment);
BASE_DECLARE_FEATURE(kCruxEnableShieldsForWebSocketsFromWorkers);
BASE_DECLARE_FEATURE(kCruxWebAssemblyJitless);
BASE_DECLARE_FEATURE(kCruxV8JitlessMode);
#if BUILDFLAG(IS_ANDROID)
BASE_DECLARE_FEATURE(kCruxAndroidDynamicColorsByDefault);
BASE_DECLARE_FEATURE(kCruxFreshNtpAfterIdleExperiment);
BASE_DECLARE_FEATURE(kCruxCustomSearchEngines);
BASE_DECLARE_FEATURE(kCruxAndroidTabGroupsSettings);
BASE_DECLARE_FEATURE(kCruxAndroidMergeInstallPwaAndCreateShortcut);
BASE_DECLARE_FEATURE(kCruxAndroidExtensions);
#endif  // BUILDFLAG(IS_ANDROID)

extern const base::FeatureParam<std::string> kCruxDayZeroExperimentVariant;

#if BUILDFLAG(IS_ANDROID)
extern const base::FeatureParam<std::string>
    kCruxFreshNtpAfterIdleExperimentVariant;
#endif  // BUILDFLAG(IS_ANDROID)

}  // namespace features

#endif  // CRUX_BROWSER_CRUX_BROWSER_FEATURES_H_
