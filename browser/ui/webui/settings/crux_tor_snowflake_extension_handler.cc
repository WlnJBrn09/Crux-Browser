// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/settings/crux_tor_snowflake_extension_handler.h"

#include <memory>
#include <string>

#include "base/check.h"
#include "base/check_op.h"
#include "crux/components/tor/pref_names.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/extensions/webstore_install_with_prompt.h"
#include "chrome/browser/profiles/profile.h"
#include "components/prefs/pref_service.h"
#include "content/public/browser/web_contents.h"
#include "extensions/browser/extension_allowlist.h"
#include "extensions/browser/extension_registrar.h"
#include "extensions/browser/extension_registry.h"
#include "extensions/browser/extension_system.h"

namespace {
// https://chrome.google.com/webstore/detail/snowflake/mafpmfcccpbjnhfhjnllmmalhifmlcie
constexpr char kSnowflakeExtensionId[] = "mafpmfcccpbjnhfhjnllmmalhifmlcie";
}  // namespace

class SnowflakeWebstoreInstaller final
    : public extensions::WebstoreInstallWithPrompt {
 public:
  using WebstoreInstallWithPrompt::WebstoreInstallWithPrompt;

 private:
  ~SnowflakeWebstoreInstaller() final = default;

  std::unique_ptr<extensions::InstallPromptData> CreateInstallPrompt()
      const final {
    return nullptr;
  }
  bool ShouldShowPostInstallUI() const final { return true; }
};

CruxTorSnowflakeExtensionHandler::CruxTorSnowflakeExtensionHandler() =
    default;
CruxTorSnowflakeExtensionHandler::~CruxTorSnowflakeExtensionHandler() =
    default;

void CruxTorSnowflakeExtensionHandler::RegisterMessages() {
  web_ui()->RegisterMessageCallback(
      "crux_tor.isSnowflakeExtensionAllowed",
      base::BindRepeating(
          &CruxTorSnowflakeExtensionHandler::IsSnowflakeExtensionAllowed,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "crux_tor.isSnowflakeExtensionEnabled",
      base::BindRepeating(
          &CruxTorSnowflakeExtensionHandler::IsSnowflakeExtensionEnabled,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "crux_tor.enableSnowflakeExtension",
      base::BindRepeating(
          &CruxTorSnowflakeExtensionHandler::EnableSnowflakeExtension,
          base::Unretained(this)));

  observation_.Observe(GetExtensionRegistry());
}

void CruxTorSnowflakeExtensionHandler::OnExtensionLoaded(
    content::BrowserContext* browser_context,
    const extensions::Extension* extension) {
  DCHECK(extension);
  if (extension->id() != kSnowflakeExtensionId ||
      browser_context != web_ui()->GetWebContents()->GetBrowserContext()) {
    return;
  }
  if (IsJavascriptAllowed()) {
    FireWebUIListener("tor-snowflake-extension-enabled", base::Value(true));
  }
}

void CruxTorSnowflakeExtensionHandler::OnExtensionUnloaded(
    content::BrowserContext* browser_context,
    const extensions::Extension* extension,
    extensions::UnloadedExtensionReason reason) {
  DCHECK(extension);
  if (extension->id() != kSnowflakeExtensionId ||
      browser_context != web_ui()->GetWebContents()->GetBrowserContext()) {
    return;
  }
  if (IsJavascriptAllowed()) {
    FireWebUIListener("tor-snowflake-extension-enabled", base::Value(false));
  }
}

void CruxTorSnowflakeExtensionHandler::OnExtensionInstalled(
    content::BrowserContext* browser_context,
    const extensions::Extension* extension,
    bool is_update) {
  OnExtensionLoaded(browser_context, extension);
}

void CruxTorSnowflakeExtensionHandler::OnExtensionUninstalled(
    content::BrowserContext* browser_context,
    const extensions::Extension* extension,
    extensions::UninstallReason reason) {
  OnExtensionUnloaded(browser_context, extension,
                      extensions::UnloadedExtensionReason::UNINSTALL);
}

extensions::ExtensionRegistry*
CruxTorSnowflakeExtensionHandler::GetExtensionRegistry() {
  return extensions::ExtensionRegistry::Get(
      web_ui()->GetWebContents()->GetBrowserContext());
}

bool CruxTorSnowflakeExtensionHandler::IsTorAllowedByPolicy() {
  const bool is_allowed =
      !g_browser_process->local_state()->IsManagedPreference(
          tor::prefs::kTorDisabled);
  return is_allowed;
}

void CruxTorSnowflakeExtensionHandler::IsSnowflakeExtensionAllowed(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);

  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(IsTorAllowedByPolicy()));
}

void CruxTorSnowflakeExtensionHandler::IsSnowflakeExtensionEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);

  const bool is_allowed = IsTorAllowedByPolicy();
  const bool is_enabled = GetExtensionRegistry()->enabled_extensions().Contains(
      kSnowflakeExtensionId);

  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(is_allowed && is_enabled));
}

void CruxTorSnowflakeExtensionHandler::EnableSnowflakeExtension(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 2U);

  const bool enable = args[1].GetBool();
  const bool installed = GetExtensionRegistry()->GetInstalledExtension(
                             kSnowflakeExtensionId) != nullptr;
  const bool enabled = GetExtensionRegistry()->enabled_extensions().Contains(
      kSnowflakeExtensionId);

  AllowJavascript();

  if (enable == enabled) {
    ResolveJavascriptCallback(args[0], base::Value(true));
    return;
  }

  auto* profile = Profile::FromBrowserContext(
      web_ui()->GetWebContents()->GetBrowserContext());

  if (enable) {
    if (!installed) {
      installer_ = base::MakeRefCounted<SnowflakeWebstoreInstaller>(
          kSnowflakeExtensionId, profile, /*parent_window=*/gfx::NativeWindow(),
          base::BindOnce(
              &CruxTorSnowflakeExtensionHandler::OnSnowflakeExtensionInstalled,
              weak_factory_.GetWeakPtr(), args[0].Clone()));
      installer_->BeginInstall();
    } else {
      extensions::ExtensionRegistrar::Get(profile)->EnableExtension(
          kSnowflakeExtensionId);
      ResolveJavascriptCallback(args[0], base::Value(true));
    }
  } else {
    installer_.reset();
    extensions::ExtensionRegistrar::Get(profile)->UninstallExtension(
        kSnowflakeExtensionId, extensions::UNINSTALL_REASON_INTERNAL_MANAGEMENT,
        nullptr);
    ResolveJavascriptCallback(args[0], base::Value(true));
  }
}

void CruxTorSnowflakeExtensionHandler::OnSnowflakeExtensionInstalled(
    base::Value js_callback,
    bool success,
    const std::string& error,
    extensions::webstore_install::Result result) {
  AllowJavascript();
  if (!success) {
    RejectJavascriptCallback(js_callback, base::Value(error));
  } else {
    ResolveJavascriptCallback(js_callback, base::Value(true));
  }
}
