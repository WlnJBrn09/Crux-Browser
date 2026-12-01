/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_PREFS_OBSOLETE_PREF_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_PREFS_OBSOLETE_PREF_UTIL_H_

#include "crux/components/crux_ads/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_ADS));

class PrefRegistrySimple;
class PrefService;

namespace crux_ads {

void RegisterProfilePrefsForMigration(PrefRegistrySimple* registry);
void MigrateObsoleteProfilePrefs(PrefService* prefs);

void RegisterLocalStatePrefsForMigration(PrefRegistrySimple* registry);
void MigrateObsoleteLocalStatePrefs(PrefService* local_state);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_PREFS_OBSOLETE_PREF_UTIL_H_
