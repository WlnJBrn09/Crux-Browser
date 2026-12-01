/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_account/features.h"

#include "crux/components/email_aliases/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/components/email_aliases/features.h"
#endif

namespace crux_account::features {

namespace {
BASE_FEATURE(kCruxAccount, base::FEATURE_DISABLED_BY_DEFAULT);
}  // namespace

// Process-wide: true if kCruxAccount is on, or a dependent feature (e.g.
// Email Aliases) is built and feature-flagged on. Use when per-profile state
// shouldn't or can't influence the answer.
bool IsCruxAccountEnabled() {
  return base::FeatureList::IsEnabled(kCruxAccount)
#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
         || email_aliases::features::IsEmailAliasesEnabled()
#endif
      ;
}

// Per-profile: "is Crux Account active for this profile?".
// Use for UI gating and other per-profile decisions. The result can differ
// across profiles because dependent features (Email Aliases) consult a
// per-profile pref.
bool IsCruxAccountEnabledForProfile(const PrefService& pref_service) {
  return base::FeatureList::IsEnabled(kCruxAccount)
#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
         ||
         email_aliases::features::IsEmailAliasesEnabledForProfile(pref_service)
#endif
      ;
}

const base::Feature& CruxAccountFeatureForTesting() {
  return kCruxAccount;
}

}  // namespace crux_account::features
