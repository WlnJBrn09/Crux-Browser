/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_EXTENSIONS_API_SETTINGS_PRIVATE_CRUX_PREFS_UTIL_H_
#define CRUX_BROWSER_EXTENSIONS_API_SETTINGS_PRIVATE_CRUX_PREFS_UTIL_H_

#include <string>

#define IsPrefTypeURL(...)   \
  IsPrefTypeURL_NotUsed();   \
  Profile* profile() const { \
    return profile_.get();   \
  }                          \
  bool IsPrefTypeURL(__VA_ARGS__)

#include "chrome/browser/extensions/api/settings_private/prefs_util.h"

#undef IsPrefTypeURL

namespace extensions {

class CruxPrefsUtil : public PrefsUtil {
 public:
  using PrefsUtil::PrefsUtil;
  // Gets the list of allowlisted pref keys -- that is, those which correspond
  // to prefs that clients of the settingsPrivate API may retrieve and
  // manipulate.
  const PrefsUtil::TypedPrefMap& GetAllowlistedKeys() override;

  std::optional<api::settings_private::PrefObject> GetPref(
      const std::string& name) override;
};

}  // namespace extensions

#endif  // CRUX_BROWSER_EXTENSIONS_API_SETTINGS_PRIVATE_CRUX_PREFS_UTIL_H_
