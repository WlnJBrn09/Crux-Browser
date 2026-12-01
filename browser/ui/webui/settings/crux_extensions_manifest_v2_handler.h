// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_EXTENSIONS_MANIFEST_V2_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_EXTENSIONS_MANIFEST_V2_HANDLER_H_

#include <memory>
#include <string>
#include <vector>

#include "base/feature_list.h"
#include "base/memory/weak_ptr.h"
#include "base/scoped_observation.h"
#include "chrome/browser/ui/webui/settings/settings_page_ui_handler.h"
#include "extensions/browser/extension_registry.h"
#include "extensions/browser/extension_registry_observer.h"
#include "extensions/browser/webstore_install_result.h"

namespace extensions_mv2 {
class ExtensionManifestV2Installer;
}

class CruxExtensionsManifestV2Handler
    : public settings::SettingsPageUIHandler,
      public extensions::ExtensionRegistryObserver {
 public:
  CruxExtensionsManifestV2Handler();
  CruxExtensionsManifestV2Handler(const CruxExtensionsManifestV2Handler&) =
      delete;
  CruxExtensionsManifestV2Handler& operator=(
      const CruxExtensionsManifestV2Handler&) = delete;
  ~CruxExtensionsManifestV2Handler() override;

 private:
  // SettingsPageUIHandler:
  void RegisterMessages() override;
  void OnJavascriptAllowed() override {}
  void OnJavascriptDisallowed() override {}

  // extensions::ExtensionRegistryObserver:
  void OnExtensionLoaded(content::BrowserContext* browser_context,
                         const extensions::Extension* extension) override;
  void OnExtensionUnloaded(content::BrowserContext* browser_context,
                           const extensions::Extension* extension,
                           extensions::UnloadedExtensionReason reason) override;
  void OnExtensionInstalled(content::BrowserContext* browser_context,
                            const extensions::Extension* extension,
                            bool is_update) override;
  void OnExtensionUninstalled(content::BrowserContext* browser_context,
                              const extensions::Extension* extension,
                              extensions::UninstallReason reason) override;

  void NotifyExtensionManifestV2Changed(
      content::BrowserContext* browser_context,
      const std::string& id);

  extensions::ExtensionRegistry* GetExtensionRegistry();

  void GetExtensionsManifestV2(const base::ListValue& args);
  void EnableExtensionManifestV2(const base::ListValue& args);
  void RemoveExtensionManifestV2(const base::ListValue& args);
  void OnExtensionManifestV2Installed(
      base::Value js_callback,
      bool success,
      const std::string& error,
      extensions::webstore_install::Result result);

  base::ScopedObservation<extensions::ExtensionRegistry,
                          extensions::ExtensionRegistryObserver>
      observation_{this};

  std::unique_ptr<extensions_mv2::ExtensionManifestV2Installer> installer_;
  std::vector<struct ExtensionManifestV2> extensions_;

  base::WeakPtrFactory<CruxExtensionsManifestV2Handler> weak_factory_{this};
};

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_EXTENSIONS_MANIFEST_V2_HANDLER_H_
