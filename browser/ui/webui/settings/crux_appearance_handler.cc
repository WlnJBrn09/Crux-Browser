/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/settings/crux_appearance_handler.h"

#include <optional>

#include "base/check.h"
#include "base/check_op.h"
#include "base/functional/bind.h"
#include "base/metrics/histogram_macros.h"
#include "chrome/app/chrome_command_ids.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/search/instant_service.h"
#include "chrome/browser/search/instant_service_factory.h"
#include "chrome/browser/ui/browser_commands.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/exclusive_access/exclusive_access_manager.h"
#include "chrome/browser/ui/exclusive_access/fullscreen_controller.h"
#include "chrome/common/pref_names.h"
#include "components/prefs/pref_service.h"
#include "components/tabs/public/tab_interface.h"
#include "content/public/browser/web_ui.h"
#include "crux/browser/new_tab/new_tab_shows_options.h"
#include "crux/browser/profiles/profile_util.h"
#include "crux/browser/ui/tabs/crux_tab_mode.h"
#include "crux/browser/ui/views/tabs/vertical_tab_utils.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/ntp_background_images/common/pref_names.h"

CruxAppearanceHandler::CruxAppearanceHandler() = default;

CruxAppearanceHandler::~CruxAppearanceHandler() = default;

// TODO(simonhong): Use separate handler for NTP settings.
void CruxAppearanceHandler::RegisterMessages() {
  profile_ = Profile::FromWebUI(web_ui());
  profile_state_change_registrar_.Init(profile_->GetPrefs());
  profile_state_change_registrar_.Add(
      kNewTabPageShowsOptions,
      base::BindRepeating(&CruxAppearanceHandler::OnPreferenceChanged,
                          base::Unretained(this)));
  profile_state_change_registrar_.Add(
      prefs::kHomePageIsNewTabPage,
      base::BindRepeating(&CruxAppearanceHandler::OnPreferenceChanged,
                          base::Unretained(this)));
  profile_state_change_registrar_.Add(
      prefs::kHomePage,
      base::BindRepeating(&CruxAppearanceHandler::OnPreferenceChanged,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getNewTabShowsOptionsList",
      base::BindRepeating(&CruxAppearanceHandler::GetNewTabShowsOptionsList,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "shouldShowNewTabDashboardSettings",
      base::BindRepeating(
          &CruxAppearanceHandler::ShouldShowNewTabDashboardSettings,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getIsVerticalTabsToggleEnabled",
      base::BindRepeating(
          &CruxAppearanceHandler::GetIsVerticalTabsToggleEnabled,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "toggleVerticalTabs",
      base::BindRepeating(&CruxAppearanceHandler::ToggleVerticalTabs,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setCruxTabMode",
      base::BindRepeating(&CruxAppearanceHandler::SetCruxTabMode,
                          base::Unretained(this)));

  auto* tab =
      tabs::TabInterface::MaybeGetFromContents(web_ui()->GetWebContents());
  if (!tab) {
    return;
  }

  web_ui()->RegisterMessageCallback(
      "getIsCompactModeToggleEnabled",
      base::BindRepeating(
          &CruxAppearanceHandler::GetIsCompactModeToggleEnabled,
          base::Unretained(this)));

#if BUILDFLAG(IS_MAC)
  // Unretained() is safe: |fullscreen_subscription_| is a member, so it
  // unsubscribes this callback on our destruction, before |this| dangles.
  fullscreen_subscription_ =
      ExclusiveAccessManager::From(tab->GetBrowserWindowInterface())
          ->fullscreen_controller()
          ->RegisterOnFullscreenStateChanged(base::BindRepeating(
              &CruxAppearanceHandler::OnFullscreenStateChanged,
              base::Unretained(this)));
#endif
}

bool CruxAppearanceHandler::IsVerticalTabsToggleEnabled() {
  auto* tab =
      tabs::TabInterface::MaybeGetFromContents(web_ui()->GetWebContents());
  return !tab || tabs::utils::IsVerticalTabToggleEnabled(
                     tab->GetBrowserWindowInterface());
}

bool CruxAppearanceHandler::IsCompactModeToggleEnabled() {
#if BUILDFLAG(IS_MAC)
  auto* tab =
      tabs::TabInterface::MaybeGetFromContents(web_ui()->GetWebContents());
  if (!tab) {
    return true;
  }

  auto* browser_window_interface = tab->GetBrowserWindowInterface();
  auto* exclusive_access_manager =
      browser_window_interface
          ? ExclusiveAccessManager::From(browser_window_interface)
          : nullptr;

  // Compact mode is incompatible with immersive fullscreen (see
  // WindowFeatureController::UsesImmersiveFullscreenMode()), so the toggle
  // is disabled while the browser window is fullscreen. Uses
  // IsFullscreenForBrowser() rather than the raw window fullscreen state so
  // that tab-initiated fullscreen (e.g. a fullscreened video) doesn't disable
  // the toggle.
  return !exclusive_access_manager ||
         !exclusive_access_manager->fullscreen_controller()
              ->IsFullscreenForBrowser();
#else
  return true;
#endif
}

void CruxAppearanceHandler::OnFullscreenStateChanged() {
  if (IsJavascriptAllowed()) {
    FireWebUIListener("vertical-tabs-toggle-enabled-changed",
                      base::Value(IsVerticalTabsToggleEnabled()));
    FireWebUIListener("compact-mode-toggle-enabled-changed",
                      base::Value(IsCompactModeToggleEnabled()));
  }
}

void CruxAppearanceHandler::GetIsCompactModeToggleEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(IsCompactModeToggleEnabled()));
}

void CruxAppearanceHandler::OnPreferenceChanged(const std::string& pref_name) {
  if (IsJavascriptAllowed()) {
    if (pref_name == kNewTabPageShowsOptions || pref_name == prefs::kHomePage ||
        pref_name == prefs::kHomePageIsNewTabPage) {
      FireWebUIListener(
          "show-new-tab-dashboard-settings-changed",
          base::Value(crux::ShouldNewTabShowDashboard(profile_)));
      return;
    }
  }
}

void CruxAppearanceHandler::GetNewTabShowsOptionsList(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(
      args[0], base::Value(crux::GetNewTabShowsOptionsList(profile_)));
}

void CruxAppearanceHandler::ShouldShowNewTabDashboardSettings(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(
      args[0], base::Value(crux::ShouldNewTabShowDashboard(profile_)));
}

void CruxAppearanceHandler::GetIsVerticalTabsToggleEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(args[0],
                            base::Value(IsVerticalTabsToggleEnabled()));
}

void CruxAppearanceHandler::SetCruxTabMode(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  const std::optional<int> mode = args[0].GetIfInt();
  if (!mode || *mode < 0 ||
      *mode > static_cast<int>(crux_tabs::CruxTabMode::kMaxValue)) {
    return;
  }
  crux_tabs::SetCruxTabMode(*profile_->GetPrefs(),
                            g_browser_process->local_state(),
                            static_cast<crux_tabs::CruxTabMode>(*mode));
}

void CruxAppearanceHandler::ToggleVerticalTabs(const base::ListValue& args) {
  CHECK(args.empty());
  if (auto* tab = tabs::TabInterface::MaybeGetFromContents(
          web_ui()->GetWebContents())) {
    chrome::ExecuteCommand(tab->GetBrowserWindowInterface(),
                           IDC_TOGGLE_VERTICAL_TABS);
  }
}
