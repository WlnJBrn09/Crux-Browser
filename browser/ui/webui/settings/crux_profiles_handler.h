// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_PROFILES_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_PROFILES_HANDLER_H_

#include "chrome/browser/ui/webui/settings/settings_page_ui_handler.h"

// Opens the profile picker from the Profiles settings page. Profiles are local
// to this device, so this is the only place to add or switch them.
class CruxProfilesHandler : public settings::SettingsPageUIHandler {
 public:
  CruxProfilesHandler();
  ~CruxProfilesHandler() override;

  CruxProfilesHandler(const CruxProfilesHandler&) = delete;
  CruxProfilesHandler& operator=(const CruxProfilesHandler&) = delete;

 private:
  // SettingsPageUIHandler:
  void RegisterMessages() override;
  void OnJavascriptAllowed() override {}
  void OnJavascriptDisallowed() override {}

  void HandleOpenProfilePicker(const base::ListValue& args);
  void HandleAddProfile(const base::ListValue& args);
};

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_PROFILES_HANDLER_H_
