/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_TRANSLATE_CRUX_TRANSLATE_PREFS_MIGRATION_H_
#define CRUX_BROWSER_TRANSLATE_CRUX_TRANSLATE_PREFS_MIGRATION_H_

class PrefRegistrySimple;
class PrefService;

namespace translate {

namespace prefs {
inline constexpr char kMigratedToInternalTranslation[] =
    "crux.translate_migrated_from_extension";
}  // namespace prefs

void RegisterCruxProfilePrefsForMigration(PrefRegistrySimple* registry);

void ClearMigrationCruxProfilePrefs(PrefService* prefs);

}  // namespace translate

#endif  // CRUX_BROWSER_TRANSLATE_CRUX_TRANSLATE_PREFS_MIGRATION_H_
