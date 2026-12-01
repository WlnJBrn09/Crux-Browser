/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/settings/crux_vpn/crux_vpn_handler.h"

#include <memory>

#include "base/check.h"
#include "base/command_line.h"
#include "base/files/file_path.h"
#include "base/path_service.h"
#include "base/process/launch.h"
#include "base/task/thread_pool.h"
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#include "crux/browser/crux_vpn/win/service_constants.h"
#include "crux/browser/crux_vpn/win/service_details.h"
#include "crux/browser/crux_vpn/win/storage_utils.h"
#include "crux/browser/crux_vpn/win/wireguard_utils_win.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#include "crux/components/crux_vpn/common/pref_names.h"
#include "chrome/browser/browser_process.h"
#include "components/prefs/pref_service.h"

#if BUILDFLAG(IS_WIN)
#include "crux/browser/crux_vpn/win/storage_utils.h"
#include "crux/browser/crux_vpn/win/wireguard_utils_win.h"
#endif

CruxVpnHandler::CruxVpnHandler(Profile* profile) : profile_(profile) {
  auto* service = crux_vpn::CruxVpnServiceFactory::GetForProfile(profile);
  CHECK(service);
  Observe(service);

  pref_change_registrar_.Init(g_browser_process->local_state());
  pref_change_registrar_.Add(
      crux_vpn::prefs::kCruxVPNWireguardEnabled,
      base::BindRepeating(&CruxVpnHandler::OnProtocolChanged,
                          base::Unretained(this)));
}

CruxVpnHandler::~CruxVpnHandler() = default;

void CruxVpnHandler::RegisterMessages() {
  web_ui()->RegisterMessageCallback(
      "isWireguardServiceInstalled",
      base::BindRepeating(&CruxVpnHandler::HandleIsWireguardServiceInstalled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "isCruxVpnConnected",
      base::BindRepeating(&CruxVpnHandler::HandleIsCruxVpnConnected,
                          base::Unretained(this)));
#if BUILDFLAG(IS_WIN)
  web_ui()->RegisterMessageCallback(
      "showInSystemTray",
      base::BindRepeating(&CruxVpnHandler::HandleShowInSystemTray,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setShowInSystemTray",
      base::BindRepeating(&CruxVpnHandler::SetShowInSystemTray,
                          base::Unretained(this)));
#endif
}

void CruxVpnHandler::OnProtocolChanged() {
  auto enabled =
      crux_vpn::IsCruxVPNWireguardEnabled(g_browser_process->local_state());
  crux_vpn::SetWireguardActive(enabled);
}

void CruxVpnHandler::OnWireguardServiceInstalled(
    const std::string& callback_id,
    bool success) {
  AllowJavascript();
  ResolveJavascriptCallback(callback_id, base::Value(success));
}

void CruxVpnHandler::HandleIsWireguardServiceInstalled(
    const base::ListValue& args) {
  AllowJavascript();

  ResolveJavascriptCallback(
      args[0],
      base::Value(crux_vpn::wireguard::IsWireguardServiceInstalled()));
}

void CruxVpnHandler::HandleIsCruxVpnConnected(const base::ListValue& args) {
  AllowJavascript();

  auto* service = crux_vpn::CruxVpnServiceFactory::GetForProfile(profile_);
  ResolveJavascriptCallback(args[0],
                            base::Value(service && service->IsConnected()));
}

#if BUILDFLAG(IS_WIN)
void CruxVpnHandler::HandleShowInSystemTray(const base::ListValue& args) {
  AllowJavascript();

  ResolveJavascriptCallback(args[0],
                            base::Value(crux_vpn::IsVPNTrayIconEnabled()));
}

void CruxVpnHandler::SetShowInSystemTray(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  bool value = args[0].GetBool();
  crux_vpn::EnableVPNTrayIcon(value);
  if (value) {
    crux_vpn::wireguard::ShowCruxVpnStatusTrayIcon();
  }
}
#endif

void CruxVpnHandler::OnConnectionStateChanged(
    crux_vpn::mojom::ConnectionState state) {
  AllowJavascript();
  FireWebUIListener(
      "crux-vpn-state-change",
      base::Value(state == crux_vpn::mojom::ConnectionState::CONNECTED));
}

void CruxVpnHandler::OnJavascriptAllowed() {}

void CruxVpnHandler::OnJavascriptDisallowed() {}
