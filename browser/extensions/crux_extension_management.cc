/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/extensions/crux_extension_management.h"

#include <memory>

#include "base/functional/bind.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/browser/extensions/crux_extension_provider.h"
#include "crux/browser/tor/tor_profile_service_factory.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/extensions/external_policy_loader.h"
#include "chrome/browser/profiles/profile.h"
#include "extensions/browser/extension_registry.h"

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/tor/tor_profile_manager.h"
#include "crux/components/tor/crux_tor_client_updater.h"
#include "crux/components/tor/crux_tor_pluggable_transport_updater.h"
#include "crux/components/tor/pref_names.h"
#endif

namespace extensions {

CruxExtensionManagement::CruxExtensionManagement(Profile* profile)
    : ExtensionManagement(profile) {
  extension_registry_observer_.Observe(
      ExtensionRegistry::Get(static_cast<content::BrowserContext*>(profile)));
  providers_.push_back(std::make_unique<CruxExtensionProvider>());
  if (g_browser_process->local_state()) {
    local_state_pref_change_registrar_.Init(g_browser_process->local_state());
#if BUILDFLAG(ENABLE_TOR)
    local_state_pref_change_registrar_.Add(
        tor::prefs::kTorDisabled,
        base::BindRepeating(&CruxExtensionManagement::OnTorDisabledChanged,
                            base::Unretained(this)));
    local_state_pref_change_registrar_.Add(
        tor::prefs::kBridgesConfig,
        base::BindRepeating(
            &CruxExtensionManagement::OnTorPluggableTransportChanged,
            base::Unretained(this)));
#endif
  }
  Cleanup(profile);
}

CruxExtensionManagement::~CruxExtensionManagement() {
  local_state_pref_change_registrar_.RemoveAll();
}

void CruxExtensionManagement::OnTorDisabledChanged() {
#if BUILDFLAG(ENABLE_TOR)
  if (TorProfileServiceFactory::IsTorDisabled(profile_)) {
    TorProfileManager::GetInstance().CloseAllTorWindows();
    if (g_crux_browser_process->tor_client_updater()) {
      g_crux_browser_process->tor_client_updater()->Cleanup();
    }
    if (g_crux_browser_process->tor_pluggable_transport_updater()) {
      g_crux_browser_process->tor_pluggable_transport_updater()->Cleanup();
    }
  }
#endif
}

void CruxExtensionManagement::OnTorPluggableTransportChanged() {
#if BUILDFLAG(ENABLE_TOR)
  if (TorProfileServiceFactory::GetTorBridgesConfig().use_bridges ==
      tor::BridgesConfig::Usage::kNotUsed) {
    if (g_crux_browser_process->tor_pluggable_transport_updater()) {
      g_crux_browser_process->tor_pluggable_transport_updater()->Cleanup();
    }
  }
#endif
}

void CruxExtensionManagement::Cleanup(content::BrowserContext* context) {
  // BrowserPolicyConnector enforce policy earlier than this constructor so we
  // have to manully cleanup tor executable when tor is disabled by gpo
  if (g_browser_process->local_state()) {
    OnTorDisabledChanged();
    OnTorPluggableTransportChanged();
  }
}

}  // namespace extensions
