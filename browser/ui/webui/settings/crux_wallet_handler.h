/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_WALLET_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_WALLET_HANDLER_H_

#include <string>
#include <utility>

#include "base/memory/weak_ptr.h"
#include "crux/components/crux_wallet/browser/json_rpc_service.h"
#include "crux/components/crux_wallet/browser/network_manager.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "chrome/browser/ui/webui/settings/settings_page_ui_handler.h"

class PrefService;
class Profile;
class TestCruxWalletHandler;

class CruxWalletHandler : public settings::SettingsPageUIHandler {
 public:
  CruxWalletHandler();
  ~CruxWalletHandler() override;
  CruxWalletHandler(const CruxWalletHandler&) = delete;
  CruxWalletHandler& operator=(const CruxWalletHandler&) = delete;

  void SetChainCallbackForTesting(base::OnceClosure callback) {
    chain_callback_for_testing_ = std::move(callback);
  }

 private:
  friend TestCruxWalletHandler;
  // SettingsPageUIHandler overrides:
  void RegisterMessages() override;
  void OnJavascriptAllowed() override {}
  void OnJavascriptDisallowed() override {}

  void GetAutoLockMinutes(const base::ListValue& args);
  void GetSolanaProviderOptions(const base::ListValue& args);
  void GetCardanoProviderOptions(const base::ListValue& args);
  void GetTransactionSimulationOptInStatusOptions(const base::ListValue& args);
  void RemoveChain(const base::ListValue& args);
  void ResetChain(const base::ListValue& args);
  void GetNetworksList(const base::ListValue& args);
  void GetPrepopulatedNetworksList(const base::ListValue& args);
  void AddChain(const base::ListValue& args);
  void SetDefaultNetwork(const base::ListValue& args);
  void AddHiddenNetwork(const base::ListValue& args);
  void RemoveHiddenNetwork(const base::ListValue& args);
  void IsBitcoinEnabled(const base::ListValue& args);
  void IsZCashEnabled(const base::ListValue& args);
  void IsZCashShieldedTxEnabled(const base::ListValue& args);
  void IsCardanoEnabled(const base::ListValue& args);
  void IsPolkadotEnabled(const base::ListValue& args);
  void IsCardanoDAppSupportEnabled(const base::ListValue& args);
  void IsTransactionSimulationsEnabled(const base::ListValue& args);
  void SetWalletInPrivateWindowsEnabled(const base::ListValue& args);
  void GetWalletInPrivateWindowsEnabled(const base::ListValue& args);
  void GetWeb3ProviderList(const base::ListValue& args);

  PrefService* GetPrefs();
  crux_wallet::NetworkManager* GetNetworkManager();

  void OnAddChain(base::Value javascript_callback,
                  const std::string& chain_id,
                  crux_wallet::mojom::ProviderError error,
                  const std::string& error_message);

  base::OnceClosure chain_callback_for_testing_;
  base::WeakPtrFactory<CruxWalletHandler> weak_ptr_factory_{this};
};

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_WALLET_HANDLER_H_
