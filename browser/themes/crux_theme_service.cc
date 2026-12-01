/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/themes/crux_theme_service.h"

#include "base/check_is_test.h"
#include "crux/browser/themes/crux_dark_mode_utils.h"
#include "crux/browser/themes/pref_names.h"
#include "crux/components/constants/pref_names.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "components/prefs/pref_service.h"

#if defined(TOOLKIT_VIEWS)
#include "crux/browser/ui/darker_theme/features.h"
#include "crux/browser/ui/darker_theme/pref_names.h"
#endif  // defined(TOOLKIT_VIEWS)

CruxThemeService::CruxThemeService(Profile* profile,
                                     const ThemeHelper& theme_helper)
    : ThemeService(profile, theme_helper) {
#if defined(TOOLKIT_VIEWS)
  if (base::FeatureList::IsEnabled(darker_theme::features::kCruxDarkerTheme)) {
    darker_theme_enabled_.Init(
        darker_theme::prefs::kCruxDarkerMode, profile->GetPrefs(),
        base::BindRepeating(&CruxThemeService::OnDarkerThemePrefChanged,
                            base::Unretained(this)));
  }
#endif  // defined(TOOLKIT_VIEWS)

  MigrateBrowserColorSchemeFromCruxDarkModePrefs(profile);
}

CruxThemeService::~CruxThemeService() = default;

// We replace the baseline theme with the grayscale theme - the default theme is
// blue ish while ours is gray.
bool CruxThemeService::GetIsGrayscale() const {
  return ThemeService::GetIsGrayscale() || GetIsBaseline();
}

#if defined(TOOLKIT_VIEWS)
void CruxThemeService::OnDarkerThemePrefChanged() {
  NotifyThemeChanged();
}

#endif  // defined(TOOLKIT_VIEWS)

void CruxThemeService::MigrateBrowserColorSchemeFromCruxDarkModePrefs(
    Profile* profile) {
  if (!g_browser_process) {
    CHECK_IS_TEST();
    return;
  }

  auto* prefs = profile->GetPrefs();

  // New profile starts in dark mode to match the minimal obsidian canvas.
  if (profile->IsNewProfile()) {
    prefs->SetBoolean(dark_mode::kCruxDarkModeMigrated, true);
    SetBrowserColorScheme(BrowserColorScheme::kDark);
    return;
  }

  if (prefs->GetBoolean(dark_mode::kCruxDarkModeMigrated)) {
    return;
  }

  // Migrate crux dark mode to per-profile color scheme.
  prefs->SetBoolean(dark_mode::kCruxDarkModeMigrated, true);
  dark_mode::CruxDarkModeType type = static_cast<dark_mode::CruxDarkModeType>(
      g_browser_process->local_state()->GetInteger(kCruxDarkMode));
  BrowserColorScheme scheme = BrowserColorScheme::kSystem;
  if (type == dark_mode::CruxDarkModeType::CRUX_DARK_MODE_TYPE_DARK) {
    scheme = BrowserColorScheme::kDark;
  } else if (type == dark_mode::CruxDarkModeType::CRUX_DARK_MODE_TYPE_LIGHT) {
    scheme = BrowserColorScheme::kLight;
  }
  SetBrowserColorScheme(scheme);
}
