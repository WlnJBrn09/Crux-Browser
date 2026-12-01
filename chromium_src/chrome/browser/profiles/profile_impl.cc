/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "chrome/browser/profiles/profile_impl.h"

#include "crux/browser/crux_browser_features.h"
#include "build/build_config.h"

#define ShouldRestoreOldSessionCookies \
  ShouldRestoreOldSessionCookies_ChromiumImpl

#if BUILDFLAG(IS_ANDROID)
namespace crux_policy {
void SetCruxProfilePolicyProviderProfileID(
    policy::ConfigurationPolicyProvider* provider,
    const base::FilePath& profile_path);
}

#define CRUX_PROFILE_IMPL_TAKE_PREFS_FROM_STARTUP_DATA                 \
  crux_policy::SetCruxProfilePolicyProviderProfileID(                 \
      profile_policy_connector_->GetCruxProfilePolicyProvider().get(), \
      GetPath());
#endif  // BUILDFLAG(IS_ANDROID)

#include <chrome/browser/profiles/profile_impl.cc>

#undef ShouldRestoreOldSessionCookies
#if BUILDFLAG(IS_ANDROID)
#undef CRUX_PROFILE_IMPL_TAKE_PREFS_FROM_STARTUP_DATA
#endif  // BUILDFLAG(IS_ANDROID)

bool ProfileImpl::ShouldRestoreOldSessionCookies() {
  bool should_restore = ShouldRestoreOldSessionCookies_ChromiumImpl();
  if (base::FeatureList::IsEnabled(
          features::kCruxCleanupSessionCookiesOnSessionRestore)) {
#if BUILDFLAG(IS_ANDROID)
    should_restore = false;
#else   // !BUILDFLAG(IS_ANDROID)
    if (ExitTypeService::GetLastSessionExitType(this) != ExitType::kCrashed) {
      should_restore &= StartupBrowserCreator::WasRestarted();
    }
#endif  // BUILDFLAG(IS_ANDROID)
  }
  return should_restore;
}
