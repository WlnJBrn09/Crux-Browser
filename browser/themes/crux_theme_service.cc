/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/themes/crux_theme_service.h"

#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/common/pref_names.h"
#include "components/prefs/pref_service.h"
#include "crux/ui/color/crux_system_palette.h"
#include "ui/color/system_theme.h"

CruxThemeService::CruxThemeService(Profile* profile,
                                     const ThemeHelper& theme_helper)
    : ThemeService(profile, theme_helper) {}

CruxThemeService::~CruxThemeService() = default;

void CruxThemeService::InitFromPrefs() {
#if BUILDFLAG(IS_LINUX)
  // Never the GTK/Qt theme: Linux reads this pref for the default theme.
  profile()->GetPrefs()->SetInteger(
      prefs::kSystemTheme, static_cast<int>(ui::SystemTheme::kDefault));
#endif
  ThemeService::InitFromPrefs();
  // Drop any theme picked before Crux followed the desktop, such as an
  // extension theme. Enterprise policy still wins.
  if (!UsingPolicyTheme() && !UsingDefaultTheme()) {
    UseDefaultTheme();
  }
}

bool CruxThemeService::UsingDeviceTheme() const {
  // The desktop's accent color, via the ColorProviderKey's user color.
  return !UsingPolicyTheme();
}

ThemeService::BrowserColorScheme CruxThemeService::GetBrowserColorScheme()
    const {
  if (const auto& palette = crux::GetSystemPalette()) {
    return palette->dark ? BrowserColorScheme::kDark
                         : BrowserColorScheme::kLight;
  }
  return BrowserColorScheme::kSystem;
}
