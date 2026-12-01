/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_L10N_COMMON_PREFS_H_
#define CRUX_COMPONENTS_L10N_COMMON_PREFS_H_

class PrefRegistrySimple;
class PrefService;

namespace crux_l10n {

void RegisterLocalStatePrefsForMigration(PrefRegistrySimple* registry);
void MigrateObsoleteLocalStatePrefs(PrefService* local_state);

}  // namespace crux_l10n

#endif  // CRUX_COMPONENTS_L10N_COMMON_PREFS_H_
