// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_TOR_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_TOR_HANDLER_H_

#include <memory>

#include "chrome/browser/ui/webui/settings/settings_page_ui_handler.h"
#include "components/prefs/pref_change_registrar.h"

namespace base {
class ListValue;
class Value;
}  // namespace base

class CruxTorHandler : public settings::SettingsPageUIHandler {
 public:
  CruxTorHandler();
  CruxTorHandler(const CruxTorHandler&) = delete;
  CruxTorHandler& operator=(const CruxTorHandler&) = delete;
  ~CruxTorHandler() override;

 private:
  // SettingsPageUIHandler overrides:
  void RegisterMessages() override;
  void OnJavascriptAllowed() override {}
  void OnJavascriptDisallowed() override {}

  void GetBridgesConfig(const base::ListValue& args);
  void SetBridgesConfig(const base::ListValue& args);
  void RequestBridgesCaptcha(const base::ListValue& args);
  void ResolveBridgesCaptcha(const base::ListValue& args);

  void SendResultToJavascript(bool reset_request,
                              const base::Value& callback_id,
                              const base::Value& response);

  void SetTorEnabled(const base::ListValue& args);
  void IsTorEnabled(const base::ListValue& args);
  void IsTorManaged(const base::ListValue& args);
  void OnTorEnabledChanged();

  PrefChangeRegistrar local_state_change_registrar_;

  std::unique_ptr<class BridgeRequest> request_;
};

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_TOR_HANDLER_H_
