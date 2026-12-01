/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_THEMES_CRUX_THEME_SERVICE_H_
#define CRUX_BROWSER_THEMES_CRUX_THEME_SERVICE_H_

#include "chrome/browser/themes/theme_service.h"
#include "components/prefs/pref_member.h"

class Profile;

class CruxThemeService : public ThemeService {
 public:
  explicit CruxThemeService(Profile* profile, const ThemeHelper& theme_helper);
  ~CruxThemeService() override;

  // ThemeService:
  bool GetIsGrayscale() const override;

 private:
#if defined(TOOLKIT_VIEWS)
  // Called when the darker theme pref is changed to notify that theme has
  // changed.
  void OnDarkerThemePrefChanged();
#endif  // defined(TOOLKIT_VIEWS)

  void MigrateBrowserColorSchemeFromCruxDarkModePrefs(Profile* profile);

  BooleanPrefMember darker_theme_enabled_;
};

#endif  // CRUX_BROWSER_THEMES_CRUX_THEME_SERVICE_H_
