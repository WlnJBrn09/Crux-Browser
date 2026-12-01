/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_CHROME_BROWSER_PROFILES_PROFILE_ATTRIBUTES_ENTRY_H_
#define CRUX_CHROMIUM_SRC_CHROME_BROWSER_PROFILES_PROFILE_ATTRIBUTES_ENTRY_H_

#include "build/build_config.h"

namespace base {
class DictValue;
}  // namespace base

#if BUILDFLAG(IS_WIN)
// To avoid conflicts with the macro from the Windows SDK...
#undef GetUserName
#endif

#define MigrateObsoleteProfileAttributes             \
  CruxMigrateObsoleteProfileAttributes();           \
                                                     \
 public:                                             \
  const base::DictValue* GetSerpMetrics() const;     \
  void SetSerpMetrics(base::DictValue serp_metrics); \
                                                     \
 private:                                            \
  friend class ProfileAttributeMigrationTest;        \
  void MigrateObsoleteProfileAttributes

#include <chrome/browser/profiles/profile_attributes_entry.h>  // IWYU pragma: export
#undef MigrateObsoleteProfileAttributes

#endif  // CRUX_CHROMIUM_SRC_CHROME_BROWSER_PROFILES_PROFILE_ATTRIBUTES_ENTRY_H_
