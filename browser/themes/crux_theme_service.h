/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_THEMES_CRUX_THEME_SERVICE_H_
#define CRUX_BROWSER_THEMES_CRUX_THEME_SERVICE_H_

#include "chrome/browser/themes/theme_service.h"

class Profile;

// Crux has no themes of its own: the UI is painted with the desktop's palette
// (see crux/ui/color/crux_system_palette.h), or else follows the desktop's
// light/dark setting and accent color.
class CruxThemeService : public ThemeService {
 public:
  explicit CruxThemeService(Profile* profile, const ThemeHelper& theme_helper);
  ~CruxThemeService() override;

  // ThemeService:
  void InitFromPrefs() override;
  bool UsingDeviceTheme() const override;
  BrowserColorScheme GetBrowserColorScheme() const override;
};

#endif  // CRUX_BROWSER_THEMES_CRUX_THEME_SERVICE_H_
