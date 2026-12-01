/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_THEMES_CRUX_DARK_MODE_UTILS_H_
#define CRUX_BROWSER_THEMES_CRUX_DARK_MODE_UTILS_H_

class PrefRegistrySimple;

namespace dark_mode {

// Don't use this enum anymore. It's deprecated and only used for migration.
enum class CruxDarkModeType {
  // DEFAULT type acts as two ways depends on system theme mode.
  // If system dark mode is not supported, we override it with channel based
  // policy. In this case, user can see dark or light option in settings.
  // Otherwise, it acts like system dark mode mode. It respects system's dark
  // mode. In this case, user can see all three options in theme settings.
  CRUX_DARK_MODE_TYPE_DEFAULT,
  CRUX_DARK_MODE_TYPE_DARK,
  CRUX_DARK_MODE_TYPE_LIGHT,
};

// APIs for prefs.
void RegisterCruxDarkModeLocalStatePrefs(PrefRegistrySimple* registry);

}  // namespace dark_mode

#endif  // CRUX_BROWSER_THEMES_CRUX_DARK_MODE_UTILS_H_
