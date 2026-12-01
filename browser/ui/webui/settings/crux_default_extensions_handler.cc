/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/settings/crux_default_extensions_handler.h"

#include <memory>
#include <string>

#include "base/check_op.h"
#include "base/functional/bind.h"
#include "base/values.h"
#include "crux/browser/extensions/crux_component_loader.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/decentralized_dns/core/constants.h"
#include "crux/components/decentralized_dns/core/utils.h"
#include "chrome/browser/about_flags.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/extensions/component_loader.h"
#include "chrome/browser/extensions/webstore_install_with_prompt.h"
#include "chrome/browser/media/router/media_router_feature.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window.h"
#include "chrome/browser/ui/select_file_policy/chrome_select_file_policy.h"
#include "chrome/common/chrome_switches.h"
#include "chrome/common/pref_names.h"
#include "components/grit/crux_components_strings.h"
#include "components/prefs/pref_service.h"
#include "components/webui/flags/flags_ui_constants.h"
#include "components/webui/flags/pref_service_flags_storage.h"
#include "content/public/browser/web_ui.h"
#include "extensions/browser/extension_registrar.h"
#include "extensions/browser/extension_registry.h"
#include "extensions/browser/extension_system.h"
#include "extensions/common/constants.h"
#include "extensions/common/feature_switch.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/shell_dialogs/selected_file_info.h"

#if BUILDFLAG(ENABLE_WIDEVINE)
#include "crux/browser/widevine/widevine_utils.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#include "crux/components/crux_wallet/browser/pref_names.h"
#include "crux/components/crux_wallet/browser/tx_service.h"
#include "crux/components/crux_wallet/common/common_utils.h"
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

using decentralized_dns::EnsOffchainResolveMethod;
using decentralized_dns::ResolveMethodTypes;

namespace {

template <typename T>
base::DictValue MakeSelectValue(T value, const std::u16string& name) {
  base::DictValue item;
  item.Set("value", base::Value(static_cast<int>(value)));
  item.Set("name", base::Value(name));
  return item;
}

base::ListValue GetResolveMethodList() {
  base::ListValue list;
  list.Append(MakeSelectValue(
      ResolveMethodTypes::ASK,
      l10n_util::GetStringUTF16(IDS_DECENTRALIZED_DNS_RESOLVE_OPTION_ASK)));
  list.Append(
      MakeSelectValue(ResolveMethodTypes::DISABLED,
                      l10n_util::GetStringUTF16(
                          IDS_DECENTRALIZED_DNS_RESOLVE_OPTION_DISABLED)));
  list.Append(MakeSelectValue(
      ResolveMethodTypes::ENABLED,
      l10n_util::GetStringUTF16(IDS_DECENTRALIZED_DNS_RESOLVE_OPTION_ENABLED)));

  return list;
}

base::ListValue GetEnsOffchainResolveMethodList() {
  base::ListValue list;
  list.Append(MakeSelectValue(
      EnsOffchainResolveMethod::kAsk,
      l10n_util::GetStringUTF16(
          IDS_DECENTRALIZED_DNS_ENS_OFFCHAIN_RESOLVE_OPTION_ASK)));
  list.Append(MakeSelectValue(
      EnsOffchainResolveMethod::kDisabled,
      l10n_util::GetStringUTF16(
          IDS_DECENTRALIZED_DNS_ENS_OFFCHAIN_RESOLVE_OPTION_DISABLED)));
  list.Append(MakeSelectValue(
      EnsOffchainResolveMethod::kEnabled,
      l10n_util::GetStringUTF16(
          IDS_DECENTRALIZED_DNS_ENS_OFFCHAIN_RESOLVE_OPTION_ENABLED)));

  return list;
}
}  // namespace

CruxDefaultExtensionsHandler::CruxDefaultExtensionsHandler()
    : weak_ptr_factory_(this) {
#if BUILDFLAG(ENABLE_WIDEVINE)
  was_widevine_enabled_ = ::IsWidevineEnabled();
#endif
}

CruxDefaultExtensionsHandler::~CruxDefaultExtensionsHandler() = default;

void CruxDefaultExtensionsHandler::RegisterMessages() {
  profile_ = Profile::FromWebUI(web_ui());
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  web_ui()->RegisterMessageCallback(
      "resetWallet",
      base::BindRepeating(&CruxDefaultExtensionsHandler::ResetWallet,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "resetTransactionInfo",
      base::BindRepeating(&CruxDefaultExtensionsHandler::ResetTransactionInfo,
                          base::Unretained(this)));

  if (crux_wallet::IsZCashShieldedTransactionsEnabled()) {
    web_ui()->RegisterMessageCallback(
        "resetZCashSyncState",
        base::BindRepeating(&CruxDefaultExtensionsHandler::ResetZCashSyncState,
                            base::Unretained(this)));
  }
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

  // TODO(petemill): If anything outside this handler is responsible for causing
  // restart-neccessary actions, then this should be moved to a generic handler
  // and the flag should be moved to somewhere more static / singleton-like.
  web_ui()->RegisterMessageCallback(
      "getRestartNeeded",
      base::BindRepeating(&CruxDefaultExtensionsHandler::GetRestartNeeded,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setWidevineEnabled",
      base::BindRepeating(&CruxDefaultExtensionsHandler::SetWidevineEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "isWidevineEnabled",
      base::BindRepeating(&CruxDefaultExtensionsHandler::IsWidevineEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getDecentralizedDnsResolveMethodList",
      base::BindRepeating(
          &CruxDefaultExtensionsHandler::GetDecentralizedDnsResolveMethodList,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getEnsOffchainResolveMethodList",
      base::BindRepeating(
          &CruxDefaultExtensionsHandler::GetEnsOffchainResolveMethodList,
          base::Unretained(this)));

  // Can't call this in ctor because it needs to access web_ui().
  InitializePrefCallbacks();
}

void CruxDefaultExtensionsHandler::InitializePrefCallbacks() {
#if BUILDFLAG(ENABLE_WIDEVINE)
  local_state_change_registrar_.Init(g_browser_process->local_state());
  local_state_change_registrar_.Add(
      kWidevineEnabled,
      base::BindRepeating(
          &CruxDefaultExtensionsHandler::OnWidevineEnabledChanged,
          base::Unretained(this)));
#endif
  pref_change_registrar_.Init(profile_->GetPrefs());
}

bool CruxDefaultExtensionsHandler::IsRestartNeeded() {
#if BUILDFLAG(ENABLE_WIDEVINE)
  if (was_widevine_enabled_ != ::IsWidevineEnabled()) {
    return true;
  }
#endif

  return false;
}

void CruxDefaultExtensionsHandler::GetRestartNeeded(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);

  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(IsRestartNeeded()));
}

#if BUILDFLAG(ENABLE_CRUX_WALLET)
void CruxDefaultExtensionsHandler::ResetZCashSyncState(
    const base::ListValue& args) {
  auto* crux_wallet_service =
      crux_wallet::CruxWalletServiceFactory::GetServiceForContext(profile_);
  if (!crux_wallet_service) {
    return;
  }
  auto* zcash_wallet_service = crux_wallet_service->GetZcashWalletService();
  if (!zcash_wallet_service) {
    return;
  }
  zcash_wallet_service->Reset();
}

void CruxDefaultExtensionsHandler::ResetWallet(const base::ListValue& args) {
  auto* crux_wallet_service =
      crux_wallet::CruxWalletServiceFactory::GetServiceForContext(profile_);
  if (crux_wallet_service) {
    crux_wallet_service->Reset();
  }
}

void CruxDefaultExtensionsHandler::ResetTransactionInfo(
    const base::ListValue& args) {
  auto* crux_wallet_service =
      crux_wallet::CruxWalletServiceFactory::GetServiceForContext(profile_);
  if (crux_wallet_service) {
    crux_wallet_service->tx_service()->Reset();
  }
}
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

bool CruxDefaultExtensionsHandler::IsExtensionInstalled(
    const std::string& extension_id) const {
  extensions::ExtensionRegistry* registry = extensions::ExtensionRegistry::Get(
      static_cast<content::BrowserContext*>(profile_));
  return registry && registry->GetInstalledExtension(extension_id);
}

void CruxDefaultExtensionsHandler::OnInstallResult(
    const std::string& pref_name,
    bool success,
    const std::string& error,
    extensions::webstore_install::Result result) {
  if (result != extensions::webstore_install::Result::SUCCESS &&
      result != extensions::webstore_install::Result::LAUNCH_IN_PROGRESS) {
    profile_->GetPrefs()->SetBoolean(pref_name, false);
  }
}

void CruxDefaultExtensionsHandler::OnRestartNeededChanged() {
  if (IsJavascriptAllowed()) {
    FireWebUIListener("crux-needs-restart-changed",
                      base::Value(IsRestartNeeded()));
  }
}

void CruxDefaultExtensionsHandler::SetWidevineEnabled(
    const base::ListValue& args) {
#if BUILDFLAG(ENABLE_WIDEVINE)
  CHECK_EQ(args.size(), 1U);
  bool enabled = args[0].GetBool();
  enabled ? EnableWidevineCdm() : DisableWidevineCdm();
  AllowJavascript();
#endif
}

void CruxDefaultExtensionsHandler::IsWidevineEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(args[0],
#if BUILDFLAG(ENABLE_WIDEVINE)
                            base::Value(::IsWidevineEnabled()));
#else
                            base::Value(false));
#endif
}

void CruxDefaultExtensionsHandler::OnWidevineEnabledChanged() {
  if (IsJavascriptAllowed()) {
    FireWebUIListener("widevine-enabled-changed",
#if BUILDFLAG(ENABLE_WIDEVINE)
                      base::Value(::IsWidevineEnabled()));
#else
                      base::Value(false));
#endif
    OnRestartNeededChanged();
  }
}

void CruxDefaultExtensionsHandler::GetDecentralizedDnsResolveMethodList(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();

  ResolveJavascriptCallback(args[0], ::GetResolveMethodList());
}

void CruxDefaultExtensionsHandler::GetEnsOffchainResolveMethodList(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();

  ResolveJavascriptCallback(args[0],
                            base::Value(::GetEnsOffchainResolveMethodList()));
}
