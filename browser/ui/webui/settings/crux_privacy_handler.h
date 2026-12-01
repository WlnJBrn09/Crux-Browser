/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_PRIVACY_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_PRIVACY_HANDLER_H_

#include <string>

#include "chrome/browser/ui/webui/settings/settings_page_ui_handler.h"
#include "components/prefs/pref_change_registrar.h"

namespace content {
class WebUIDataSource;
}

class Profile;

class CruxPrivacyHandler : public settings::SettingsPageUIHandler {
 public:
  CruxPrivacyHandler();
  CruxPrivacyHandler(const CruxPrivacyHandler&) = delete;
  CruxPrivacyHandler& operator=(const CruxPrivacyHandler&) = delete;
  ~CruxPrivacyHandler() override;
  static void AddLoadTimeData(content::WebUIDataSource* data_source,
                              Profile* profile);

 private:
  // SettingsPageUIHandler overrides:
  void RegisterMessages() override;
  void OnJavascriptAllowed() override {}
  void OnJavascriptDisallowed() override {}

  void SetLocalStateBooleanEnabled(const std::string& path,
                                   const base::ListValue& args);
  void GetLocalStateBooleanEnabled(const std::string& path,
                                   const base::ListValue& args);

  void SetStatsUsagePingEnabled(const base::ListValue& args);
  void GetStatsUsagePingEnabled(const base::ListValue& args);
  void OnStatsUsagePingEnabledChanged();

  void SetP3AEnabled(const base::ListValue& args);
  void GetP3AEnabled(const base::ListValue& args);
  void OnP3AEnabledChanged();

#if BUILDFLAG(IS_WIN)
  void OnWindowsRecallDisabledChanged();
#endif

  raw_ptr<Profile> profile_ = nullptr;
  PrefChangeRegistrar local_state_change_registrar_;
};

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_PRIVACY_HANDLER_H_
