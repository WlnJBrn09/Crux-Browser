/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_browser_features.h"

#include "crux/components/v8/buildflags/buildflags.h"
#include "build/build_config.h"

namespace features {

BASE_FEATURE(kCruxNewTabPageRefreshEnabled,
             base::FEATURE_ENABLED_BY_DEFAULT);

// Cleanup Session Cookies on browser restart if Session Restore is enabled.
BASE_FEATURE(kCruxCleanupSessionCookiesOnSessionRestore,
             base::FEATURE_ENABLED_BY_DEFAULT);

// Sanitize url before copying, replaces default ctrl+c hotkey for urls.
BASE_FEATURE(kCruxCopyCleanLinkByDefault,
             "crux-copy-clean-link-by-default",
#if BUILDFLAG(IS_MAC)
             base::FEATURE_DISABLED_BY_DEFAULT
#else
             base::FEATURE_ENABLED_BY_DEFAULT
#endif
);

BASE_FEATURE(kCruxCopyCleanLinkFromJs,
             base::FEATURE_DISABLED_BY_DEFAULT);

// Enables rounded corners on the main content areas by default (when the user
// has not explicitly set the pref).
BASE_FEATURE(kCruxRoundedCornersByDefault,
             "crux-web-view-rounded-corners",
             base::FEATURE_DISABLED_BY_DEFAULT);

// Disable download warnings for dangerous files when Safe Browsing is
// disabled.
BASE_FEATURE(kCruxOverrideDownloadDangerLevel,
             "crux-override-download-danger-level",
             base::FEATURE_DISABLED_BY_DEFAULT);

// Enable "day zero" experiment modifications, for potential user
// retention improvements.
BASE_FEATURE(kCruxDayZeroExperiment,
             base::FEATURE_DISABLED_BY_DEFAULT);

// Allows Crux shields to intercept WebSocket requests coming from
// Shared/Service workers.
BASE_FEATURE(kCruxEnableShieldsForWebSocketsFromWorkers,
             base::FEATURE_ENABLED_BY_DEFAULT);

#if BUILDFLAG(CRUX_V8_ENABLE_DRUMBRAKE)
// Run WebAssembly code in the DrumBrake interpreter instead of the optimizing
// compiler. Automatically enabled when V8 is in jitless mode.
BASE_FEATURE(kCruxWebAssemblyJitless,
             base::FEATURE_DISABLED_BY_DEFAULT);
#endif  // BUILDFLAG(CRUX_V8_ENABLE_DRUMBRAKE)

// Controls V8 jitless mode. When enabled, V8 runs in jitless
// mode, which reduces performance but improves security.
BASE_FEATURE(kCruxV8JitlessMode,
             base::FEATURE_DISABLED_BY_DEFAULT);

#if BUILDFLAG(IS_ANDROID)
// Controls the dynamic colors preference default when the user has not made a
// choice. Dynamic colors are available on Android 12 and above.
BASE_FEATURE(kCruxAndroidDynamicColorsByDefault,
             base::FEATURE_ENABLED_BY_DEFAULT);

// Enable fresh NTP display after idle expiration on Android.
// This feature allows showing a refreshed NTP when the app has been idle
// for a specified duration.
BASE_FEATURE(kCruxFreshNtpAfterIdleExperiment,
             base::FEATURE_ENABLED_BY_DEFAULT);

// Enable custom search engines on Android, allowing users to add, edit, and
// remove their own search engine entries from the search engine settings.
BASE_FEATURE(kCruxCustomSearchEngines, base::FEATURE_ENABLED_BY_DEFAULT);

// Expose Crux's replacement "Tabs and tab groups" settings screen on Android.
BASE_FEATURE(kCruxAndroidTabGroupsSettings, base::FEATURE_ENABLED_BY_DEFAULT);

// Merge the "Install" and "Create shortcut" app menu options into a single
// "Add to Home screen" action on Android.
BASE_FEATURE(kCruxAndroidMergeInstallPwaAndCreateShortcut,
             base::FEATURE_DISABLED_BY_DEFAULT);

// Enable browser extensions on Android.
BASE_FEATURE(kCruxAndroidExtensions, base::FEATURE_DISABLED_BY_DEFAULT);
#endif  // BUILDFLAG(IS_ANDROID)

// The variant of the "day zero" experiment. i.e. A, B, C, D, etc.
const base::FeatureParam<std::string> kCruxDayZeroExperimentVariant{
    &kCruxDayZeroExperiment,
    /*name=*/"variant",
    /*default_value=*/""};

#if BUILDFLAG(IS_ANDROID)
// The variant of the fresh NTP experiment: B (the default) or A for the control
// arm.
const base::FeatureParam<std::string> kCruxFreshNtpAfterIdleExperimentVariant{
    &kCruxFreshNtpAfterIdleExperiment,
    /*name=*/"variant",
    /*default_value=*/"B"};
#endif  // BUILDFLAG(IS_ANDROID)

}  // namespace features
