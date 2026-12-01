// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_SHIELDS_CORE_COMMON_FEATURES_H_
#define CRUX_COMPONENTS_CRUX_SHIELDS_CORE_COMMON_FEATURES_H_

#include <cstddef>
#include <string>

#include "base/feature_list.h"
#include "base/metrics/field_trial_params.h"
#include "base/time/time.h"

namespace crux_shields {
namespace features {
BASE_DECLARE_FEATURE(kAdBlockDefaultResourceUpdateInterval);
BASE_DECLARE_FEATURE(kCruxAdblockCnameUncloaking);
BASE_DECLARE_FEATURE(kCruxAdblockCollapseBlockedElements);
BASE_DECLARE_FEATURE(kCruxAdblockCookieListDefault);
BASE_DECLARE_FEATURE(kCruxAdblockCosmeticFiltering);
BASE_DECLARE_FEATURE(kCruxAdblockProceduralFiltering);
BASE_DECLARE_FEATURE(kCruxAdblockCspRules);
BASE_DECLARE_FEATURE(kCruxAdblockDefault1pBlocking);
BASE_DECLARE_FEATURE(kCruxAdblockMobileNotificationsListDefault);
BASE_DECLARE_FEATURE(kCruxAdblockExperimentalListDefault);
BASE_DECLARE_FEATURE(kCruxAdblockScriptletDebugLogs);
BASE_DECLARE_FEATURE(kCruxAdblockShowHiddenComponents);
BASE_DECLARE_FEATURE(kCruxDomainBlock);
BASE_DECLARE_FEATURE(kCruxDomainBlock1PES);
BASE_DECLARE_FEATURE(kCruxExtensionNetworkBlocking);
BASE_DECLARE_FEATURE(kCruxFarbling);
BASE_DECLARE_FEATURE(kCruxFarblingTokenReset);
BASE_DECLARE_FEATURE(kCruxReduceLanguage);
BASE_DECLARE_FEATURE(kCruxShredFeature);
BASE_DECLARE_FEATURE(kCruxShredCacheData);
BASE_DECLARE_FEATURE(kCruxIOSDebugAdblock);
BASE_DECLARE_FEATURE(kCruxIOSEnableFarblingPlugins);
BASE_DECLARE_FEATURE(kCruxShowStrictFingerprintingMode);
BASE_DECLARE_FEATURE(kCosmeticFilteringExtraPerfMetrics);
BASE_DECLARE_FEATURE(kCosmeticFilteringJsPerformance);
BASE_DECLARE_FEATURE(kCosmeticFilteringSyncLoad);
BASE_DECLARE_FEATURE(kBlockAllCookiesToggle);
BASE_DECLARE_FEATURE(kCruxShieldsElementPicker);
BASE_DECLARE_FEATURE(kWebKitAdvancedPrivacyProtections);
BASE_DECLARE_FEATURE(kWebKitGlobalPrivacyControl);
BASE_DECLARE_FEATURE(kTransitionToUpstreamHttpsUpgrades);
extern const base::FeatureParam<int> kComponentUpdateCheckIntervalMins;
extern const base::FeatureParam<std::string>
    kCosmeticFilteringSubFrameFirstSelectorsPollingDelayMs;
extern const base::FeatureParam<std::string>
    kCosmeticFilteringswitchToSelectorsPollingThreshold;
extern const base::FeatureParam<std::string>
    kCosmeticFilteringFetchNewClassIdRulesThrottlingMs;
BASE_DECLARE_FEATURE(kAdblockOverrideRegexDiscardPolicy);
extern const base::FeatureParam<int>
    kAdblockOverrideRegexDiscardPolicyCleanupIntervalSec;
extern const base::FeatureParam<int>
    kAdblockOverrideRegexDiscardPolicyDiscardUnusedSec;

BASE_DECLARE_FEATURE(kAdblockOnlyMode);
// The number of times the shields are disabled before showing the Ad Block Only
// mode prompt in Shields Panel.
inline constexpr base::FeatureParam<int>
    kAdblockOnlyModePromptAfterShieldsDisabledCount{
        &kAdblockOnlyMode, "prompt_after_shields_disabled_count", 5};
// The time interval after which the Ad Block Only mode repeated reloads prompt
// is shown.
inline constexpr base::FeatureParam<base::TimeDelta>
    kAdblockOnlyModePromptAfterPageReloadsInterval{
        &kAdblockOnlyMode, "prompt_after_page_reloads_interval",
        base::Seconds(10)};
// The minimum number of times the page is reloaded before showing the Ad Block
// Only mode repeated reloads prompt.
inline constexpr base::FeatureParam<size_t>
    kAdblockOnlyModePromptAfterPageReloadsMin{
        &kAdblockOnlyMode, "prompt_after_page_reloads_min", 0};
// The maximum number of times the page is reloaded before showing the Ad Block
// Only mode repeated reloads prompt.
inline constexpr base::FeatureParam<size_t>
    kAdblockOnlyModePromptAfterPageReloadsMax{
        &kAdblockOnlyMode, "prompt_after_page_reloads_max", 0};

BASE_DECLARE_FEATURE(kShowUpdatedShieldsPanel);

BASE_DECLARE_FEATURE(kAdblockDATCache);

}  // namespace features
}  // namespace crux_shields

#endif  // CRUX_COMPONENTS_CRUX_SHIELDS_CORE_COMMON_FEATURES_H_
