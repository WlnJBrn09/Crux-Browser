/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/settings/crux_wallet_handler.h"

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "base/check.h"
#include "base/check_op.h"
#include "base/functional/bind.h"
#include "base/json/json_writer.h"
#include "base/values.h"
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#include "crux/components/crux_wallet/browser/blockchain_registry.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#include "crux/components/crux_wallet/browser/json_rpc_service.h"
#include "crux/components/crux_wallet/browser/pref_names.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/common_utils.h"
#include "crux/components/crux_wallet/common/value_conversion_utils.h"
#include "crux/grit/crux_generated_resources.h"
#include "chrome/browser/profiles/profile.h"
#include "components/prefs/pref_service.h"
#include "content/public/browser/web_ui.h"
#include "ui/base/l10n/l10n_util.h"

namespace {

base::DictValue MakeSelectValue(const std::u16string& name,
                                ::crux_wallet::mojom::DefaultWallet value) {
  base::DictValue item;
  item.Set("value", static_cast<int>(value));
  item.Set("name", name);
  return item;
}

base::DictValue MakeSelectValue(
    const std::u16string& name,
    ::crux_wallet::mojom::BlowfishOptInStatus value) {
  base::DictValue item;
  item.Set("value", static_cast<int>(value));
  item.Set("name", name);
  return item;
}

std::optional<crux_wallet::mojom::CoinType> ToCoinType(
    std::optional<int> val) {
  if (!val) {
    return std::nullopt;
  }
  auto result = static_cast<crux_wallet::mojom::CoinType>(*val);
  if (!crux_wallet::mojom::IsKnownEnumValue(result)) {
    return std::nullopt;
  }
  return result;
}

}  // namespace

CruxWalletHandler::CruxWalletHandler() = default;
CruxWalletHandler::~CruxWalletHandler() = default;

void CruxWalletHandler::RegisterMessages() {
  web_ui()->RegisterMessageCallback(
      "getAutoLockMinutes",
      base::BindRepeating(&CruxWalletHandler::GetAutoLockMinutes,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getSolanaProviderOptions",
      base::BindRepeating(&CruxWalletHandler::GetSolanaProviderOptions,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getCardanoProviderOptions",
      base::BindRepeating(&CruxWalletHandler::GetCardanoProviderOptions,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getTransactionSimulationOptInStatusOptions",
      base::BindRepeating(
          &CruxWalletHandler::GetTransactionSimulationOptInStatusOptions,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "removeChain", base::BindRepeating(&CruxWalletHandler::RemoveChain,
                                         base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "resetChain", base::BindRepeating(&CruxWalletHandler::ResetChain,
                                        base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getNetworksList",
      base::BindRepeating(&CruxWalletHandler::GetNetworksList,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getPrepopulatedNetworksList",
      base::BindRepeating(&CruxWalletHandler::GetPrepopulatedNetworksList,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "addChain", base::BindRepeating(&CruxWalletHandler::AddChain,
                                      base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setDefaultNetwork",
      base::BindRepeating(&CruxWalletHandler::SetDefaultNetwork,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "addHiddenNetwork",
      base::BindRepeating(&CruxWalletHandler::AddHiddenNetwork,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "removeHiddenNetwork",
      base::BindRepeating(&CruxWalletHandler::RemoveHiddenNetwork,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "isBitcoinEnabled",
      base::BindRepeating(&CruxWalletHandler::IsBitcoinEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "isZCashEnabled", base::BindRepeating(&CruxWalletHandler::IsZCashEnabled,
                                            base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "isZCashShieldedTxEnabled",
      base::BindRepeating(&CruxWalletHandler::IsZCashShieldedTxEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "isCardanoEnabled",
      base::BindRepeating(&CruxWalletHandler::IsCardanoEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "isPolkadotEnabled",
      base::BindRepeating(&CruxWalletHandler::IsPolkadotEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "isCardanoDAppSupportEnabled",
      base::BindRepeating(&CruxWalletHandler::IsCardanoDAppSupportEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "isTransactionSimulationsFeatureEnabled",
      base::BindRepeating(&CruxWalletHandler::IsTransactionSimulationsEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setWalletInPrivateWindowsEnabled",
      base::BindRepeating(&CruxWalletHandler::SetWalletInPrivateWindowsEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getWalletInPrivateWindowsEnabled",
      base::BindRepeating(&CruxWalletHandler::GetWalletInPrivateWindowsEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getWeb3ProviderList",
      base::BindRepeating(&CruxWalletHandler::GetWeb3ProviderList,
                          base::Unretained(this)));
}

void CruxWalletHandler::GetAutoLockMinutes(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(args[0],
                            base::Value(GetPrefs()->GetInteger(
                                crux_wallet::kCruxWalletAutoLockMinutes)));
}

void CruxWalletHandler::GetSolanaProviderOptions(const base::ListValue& args) {
  base::ListValue list;
  list.Append(MakeSelectValue(
      l10n_util::GetStringUTF16(
          IDS_CRUX_WALLET_WEB3_PROVIDER_CRUX_PREFER_EXTENSIONS),
      ::crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension));
  list.Append(MakeSelectValue(
      l10n_util::GetStringUTF16(IDS_CRUX_WALLET_WEB3_PROVIDER_CRUX),
      ::crux_wallet::mojom::DefaultWallet::CruxWallet));
  list.Append(MakeSelectValue(
      l10n_util::GetStringUTF16(IDS_CRUX_WALLET_WEB3_PROVIDER_NONE),
      ::crux_wallet::mojom::DefaultWallet::None));
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(args[0], list);
}

void CruxWalletHandler::GetCardanoProviderOptions(
    const base::ListValue& args) {
  base::ListValue list;
  list.Append(MakeSelectValue(
      l10n_util::GetStringUTF16(IDS_CRUX_WALLET_WEB3_PROVIDER_CRUX),
      ::crux_wallet::mojom::DefaultWallet::CruxWallet));
  list.Append(MakeSelectValue(
      l10n_util::GetStringUTF16(IDS_CRUX_WALLET_WEB3_PROVIDER_NONE),
      ::crux_wallet::mojom::DefaultWallet::None));
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(args[0], list);
}

void CruxWalletHandler::GetTransactionSimulationOptInStatusOptions(
    const base::ListValue& args) {
  base::ListValue list;
  list.Append(
      MakeSelectValue(l10n_util::GetStringUTF16(IDS_SETTINGS_SELECT_VALUE_ASK),
                      ::crux_wallet::mojom::BlowfishOptInStatus::kUnset));
  list.Append(
      MakeSelectValue(l10n_util::GetStringUTF16(IDS_SETTINGS_SELECT_VALUE_YES),
                      ::crux_wallet::mojom::BlowfishOptInStatus::kAllowed));
  list.Append(
      MakeSelectValue(l10n_util::GetStringUTF16(IDS_SETTINGS_SELECT_VALUE_NO),
                      ::crux_wallet::mojom::BlowfishOptInStatus::kDenied));

  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(args[0], list);
}

void CruxWalletHandler::RemoveChain(const base::ListValue& args) {
  CHECK_EQ(args.size(), 3U);
  AllowJavascript();

  auto* chain_id = args[1].GetIfString();
  auto coin = ToCoinType(args[2].GetIfInt());
  if (!chain_id || !coin) {
    ResolveJavascriptCallback(args[0], base::Value());
    return;
  }

  GetNetworkManager()->RemoveCustomNetwork(*chain_id, *coin);
  ResolveJavascriptCallback(args[0], base::Value(true));
}

void CruxWalletHandler::ResetChain(const base::ListValue& args) {
  CHECK_EQ(args.size(), 3U);
  AllowJavascript();

  auto* chain_id = args[1].GetIfString();
  auto coin = ToCoinType(args[2].GetIfInt());
  if (!chain_id || !coin) {
    ResolveJavascriptCallback(args[0], base::Value());
    return;
  }

  DCHECK(GetNetworkManager()->CustomChainExists(*chain_id, *coin));
  GetNetworkManager()->RemoveCustomNetwork(*chain_id, *coin);
  DCHECK(GetNetworkManager()->KnownChainExists(*chain_id, *coin));
  ResolveJavascriptCallback(args[0], base::Value(true));
}

void CruxWalletHandler::GetNetworksList(const base::ListValue& args) {
  CHECK_EQ(args.size(), 2U);
  base::DictValue result;
  auto coin = ToCoinType(args[1].GetIfInt());
  if (!coin) {
    ResolveJavascriptCallback(args[0], base::Value());
    return;
  }

  result.Set("defaultNetwork",
             GetNetworkManager()->GetCurrentChainId(*coin, std::nullopt));

  auto& networks = result.Set("networks", base::ListValue())->GetList();
  for (const auto& it : GetNetworkManager()->GetAllChains()) {
    if (it->coin == coin) {
      networks.Append(crux_wallet::NetworkInfoToValue(*it));
    }
  }
  auto& known_networks =
      result.Set("knownNetworks", base::ListValue())->GetList();
  for (const auto& it : GetNetworkManager()->GetAllKnownChains(*coin)) {
    known_networks.Append(it->chain_id);
  }

  auto& custom_networks =
      result.Set("customNetworks", base::ListValue())->GetList();
  for (const auto& it : GetNetworkManager()->GetAllCustomChains(*coin)) {
    custom_networks.Append(it->chain_id);
  }

  auto& hidden_networks =
      result.Set("hiddenNetworks", base::ListValue())->GetList();
  for (const auto& it : GetNetworkManager()->GetHiddenNetworks(*coin)) {
    hidden_networks.Append(it);
  }

  AllowJavascript();
  ResolveJavascriptCallback(args[0], result);
}

void CruxWalletHandler::GetPrepopulatedNetworksList(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();

  base::ListValue networks;

  auto* blockchain_registry = crux_wallet::BlockchainRegistry::GetInstance();
  if (!blockchain_registry) {
    ResolveJavascriptCallback(args[0], networks);
    return;
  }

  for (const auto& it : blockchain_registry->GetPrepopulatedNetworks()) {
    networks.Append(crux_wallet::NetworkInfoToValue(*it));
  }

  ResolveJavascriptCallback(args[0], networks);
}

void CruxWalletHandler::OnAddChain(base::Value javascript_callback,
                                    const std::string& chain_id,
                                    crux_wallet::mojom::ProviderError error,
                                    const std::string& error_message) {
  base::ListValue result;
  result.Append(error == crux_wallet::mojom::ProviderError::kSuccess);
  result.Append(error_message);
  ResolveJavascriptCallback(javascript_callback, result);
  if (chain_callback_for_testing_) {
    std::move(chain_callback_for_testing_).Run();
  }
}

void CruxWalletHandler::AddChain(const base::ListValue& args) {
  CHECK_EQ(args.size(), 2U);
  AllowJavascript();
  auto* crux_wallet_service =
      crux_wallet::CruxWalletServiceFactory::GetServiceForContext(
          Profile::FromWebUI(web_ui()));

  crux_wallet::mojom::NetworkInfoPtr chain =
      crux_wallet::ValueToNetworkInfo(args[1]);

  if (!chain || !crux_wallet_service) {
    base::ListValue result;
    result.Append(false);
    result.Append(l10n_util::GetStringUTF8(
        IDS_SETTINGS_WALLET_NETWORKS_SUMBISSION_FAILED));
    ResolveJavascriptCallback(args[0], result);
    return;
  }

  crux_wallet_service->json_rpc_service()->AddChain(
      std::move(chain),
      base::BindOnce(&CruxWalletHandler::OnAddChain,
                     weak_ptr_factory_.GetWeakPtr(), args[0].Clone()));
}

void CruxWalletHandler::SetDefaultNetwork(const base::ListValue& args) {
  CHECK_EQ(args.size(), 3U);

  auto* chain_id = args[1].GetIfString();
  auto coin = ToCoinType(args[2].GetIfInt());
  if (!chain_id || !coin) {
    ResolveJavascriptCallback(args[0], base::Value());
    return;
  }

  AllowJavascript();
  auto* crux_wallet_service =
      crux_wallet::CruxWalletServiceFactory::GetServiceForContext(
          Profile::FromWebUI(web_ui()));
  auto result = crux_wallet_service &&
                crux_wallet_service->json_rpc_service()->SetNetwork(
                    *chain_id, *coin, std::nullopt);
  ResolveJavascriptCallback(args[0], base::Value(result));
}

void CruxWalletHandler::AddHiddenNetwork(const base::ListValue& args) {
  CHECK_EQ(args.size(), 3U);
  auto* chain_id = args[1].GetIfString();
  auto coin = ToCoinType(args[2].GetIfInt());
  if (!chain_id || !coin) {
    ResolveJavascriptCallback(args[0], base::Value());
    return;
  }

  AllowJavascript();
  GetNetworkManager()->AddHiddenNetwork(*coin, *chain_id);
  ResolveJavascriptCallback(args[0], base::Value(true));
}

void CruxWalletHandler::RemoveHiddenNetwork(const base::ListValue& args) {
  CHECK_EQ(args.size(), 3U);
  auto* chain_id = args[1].GetIfString();
  auto coin = ToCoinType(args[2].GetIfInt());
  if (!chain_id || !coin) {
    ResolveJavascriptCallback(args[0], base::Value());
    return;
  }

  AllowJavascript();
  GetNetworkManager()->RemoveHiddenNetwork(*coin, *chain_id);
  ResolveJavascriptCallback(args[0], base::Value(true));
}

PrefService* CruxWalletHandler::GetPrefs() {
  return Profile::FromWebUI(web_ui())->GetPrefs();
}

crux_wallet::NetworkManager* CruxWalletHandler::GetNetworkManager() {
  return crux_wallet::CruxWalletServiceFactory::GetInstance()
      ->GetServiceForContext(Profile::FromWebUI(web_ui()))
      ->network_manager();
}

void CruxWalletHandler::IsBitcoinEnabled(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(args[0],
                            base::Value(::crux_wallet::IsBitcoinEnabled()));
}

void CruxWalletHandler::IsZCashEnabled(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(args[0],
                            base::Value(::crux_wallet::IsZCashEnabled()));
}

void CruxWalletHandler::IsZCashShieldedTxEnabled(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(
      args[0],
      base::Value(::crux_wallet::IsZCashShieldedTransactionsEnabled()));
}

void CruxWalletHandler::IsCardanoEnabled(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(args[0],
                            base::Value(::crux_wallet::IsCardanoEnabled()));
}

void CruxWalletHandler::IsPolkadotEnabled(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(args[0],
                            base::Value(::crux_wallet::IsPolkadotEnabled()));
}

void CruxWalletHandler::IsCardanoDAppSupportEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(
      args[0], base::Value(::crux_wallet::IsCardanoDAppSupportEnabled()));
}

void CruxWalletHandler::IsTransactionSimulationsEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  AllowJavascript();
  ResolveJavascriptCallback(
      args[0], base::Value(::crux_wallet::IsTransactionSimulationsEnabled()));
}

void CruxWalletHandler::SetWalletInPrivateWindowsEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 2U);
  bool enabled = args[1].GetBool();
  Profile::FromWebUI(web_ui())->GetPrefs()->SetBoolean(
      crux_wallet::kCruxWalletPrivateWindowsEnabled, enabled);
  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(true));
}

void CruxWalletHandler::GetWalletInPrivateWindowsEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  bool enabled = Profile::FromWebUI(web_ui())->GetPrefs()->GetBoolean(
      crux_wallet::kCruxWalletPrivateWindowsEnabled);
  AllowJavascript();
  ResolveJavascriptCallback(args[0], enabled);
}

void CruxWalletHandler::GetWeb3ProviderList(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  base::ListValue list;
  list.Append(MakeSelectValue(
      l10n_util::GetStringUTF16(
          IDS_CRUX_WALLET_WEB3_PROVIDER_CRUX_PREFER_EXTENSIONS),
      ::crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension));

  list.Append(MakeSelectValue(
      l10n_util::GetStringUTF16(IDS_CRUX_WALLET_WEB3_PROVIDER_CRUX),
      ::crux_wallet::mojom::DefaultWallet::CruxWallet));

  list.Append(MakeSelectValue(
      l10n_util::GetStringUTF16(IDS_CRUX_WALLET_WEB3_PROVIDER_NONE),
      ::crux_wallet::mojom::DefaultWallet::None));

  std::string json_string;
  base::JSONWriter::Write(list, &json_string);

  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(json_string));
}
