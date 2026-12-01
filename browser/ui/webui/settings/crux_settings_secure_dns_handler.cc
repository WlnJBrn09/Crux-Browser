/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/settings/crux_settings_secure_dns_handler.h"

#include "base/feature_list.h"
#include "crux/components/crux_vpn/common/features.h"
#include "chrome/browser/browser_process.h"
#include "chrome/common/pref_names.h"
#include "components/prefs/pref_service.h"

namespace settings {

CruxSecureDnsHandler::CruxSecureDnsHandler() = default;
CruxSecureDnsHandler::~CruxSecureDnsHandler() = default;

void CruxSecureDnsHandler::OnJavascriptAllowed() {
  SecureDnsHandler::OnJavascriptAllowed();
  pref_registrar_.Init(g_browser_process->local_state());
  if (base::FeatureList::IsEnabled(
          crux_vpn::features::kCruxVPNDnsProtection)) {
    pref_registrar_.Add(
        prefs::kCruxVpnDnsConfig,
        base::BindRepeating(
            &CruxSecureDnsHandler::SendSecureDnsSettingUpdatesToJavascript,
            base::Unretained(this)));
  }
}

void CruxSecureDnsHandler::OnJavascriptDisallowed() {
  SecureDnsHandler::OnJavascriptDisallowed();
  pref_registrar_.RemoveAll();
}

}  // namespace settings
