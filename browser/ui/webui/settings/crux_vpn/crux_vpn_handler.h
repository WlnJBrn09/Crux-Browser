/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_VPN_CRUX_VPN_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_VPN_CRUX_VPN_HANDLER_H_

#include <string>

#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service_observer.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/webui/settings/settings_page_ui_handler.h"
#include "components/prefs/pref_change_registrar.h"

class CruxVpnHandler : public settings::SettingsPageUIHandler,
                        public crux_vpn::CruxVpnServiceObserver {
 public:
  explicit CruxVpnHandler(Profile* profile);
  ~CruxVpnHandler() override;

 private:
  // WebUIMessageHandler implementation.
  void RegisterMessages() override;

  void HandleIsWireguardServiceInstalled(const base::ListValue& args);
  void OnWireguardServiceInstalled(const std::string& callback_id,
                                   bool success);
  void HandleIsCruxVpnConnected(const base::ListValue& args);
#if BUILDFLAG(IS_WIN)
  void HandleShowInSystemTray(const base::ListValue& args);
  void SetShowInSystemTray(const base::ListValue& args);
#endif

  // crux_vpn::CruxVpnServiceObserver
  void OnConnectionStateChanged(
      crux_vpn::mojom::ConnectionState state) override;
  void OnProtocolChanged();

  // SettingsPageUIHandler implementation.
  void OnJavascriptAllowed() override;
  void OnJavascriptDisallowed() override;

  PrefChangeRegistrar pref_change_registrar_;
  const raw_ptr<Profile, DanglingUntriaged> profile_;
  base::WeakPtrFactory<CruxVpnHandler> weak_factory_{this};
};

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_VPN_CRUX_VPN_HANDLER_H_
