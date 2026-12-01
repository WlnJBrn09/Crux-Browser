/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_origin/crux_origin_prefs.h"

#include "crux/components/crux_origin/pref_names.h"
#include "build/build_config.h"
#include "components/prefs/pref_registry_simple.h"

namespace crux_origin {

void RegisterLocalStatePrefs(PrefRegistrySimple* registry) {
  // Register the dictionary preference that stores all Crux policy values
  registry->RegisterDictionaryPref(kCruxOriginPolicies);
  // Whether the user has validated their Crux Origin purchase at startup.
  registry->RegisterBooleanPref(kOriginPurchaseValidated, false);
  // Whether Origin policies were enforced in the previous session.
  registry->RegisterBooleanPref(kOriginPoliciesWereEnforced, false);
#if BUILDFLAG(IS_LINUX)
  // Whether the user accepted the Linux free tier without purchasing.
  registry->RegisterBooleanPref(kOriginFreeTierAccepted, false);
#endif
}

}  // namespace crux_origin
