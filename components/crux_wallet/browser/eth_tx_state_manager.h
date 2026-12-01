/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ETH_TX_STATE_MANAGER_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ETH_TX_STATE_MANAGER_H_

#include <memory>
#include <string>

#include "crux/components/crux_wallet/browser/tx_state_manager.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"

namespace crux_wallet {

class TxMeta;
class TxStorage;
class EthTxMeta;

class EthTxStateManager : public TxStateManager {
 public:
  EthTxStateManager(TxStorage& tx_storage,
                    AccountResolverDelegate& account_resolver_delegate);
  ~EthTxStateManager() override;
  EthTxStateManager(const EthTxStateManager&) = delete;
  EthTxStateManager operator=(const EthTxStateManager&) = delete;

  std::unique_ptr<EthTxMeta> GetEthTx(const std::string& id);
  std::unique_ptr<EthTxMeta> ValueToEthTxMeta(const base::DictValue& value);

 private:
  mojom::CoinType GetCoinType() const override;

  std::unique_ptr<TxMeta> ValueToTxMeta(const base::DictValue& value) override;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ETH_TX_STATE_MANAGER_H_
