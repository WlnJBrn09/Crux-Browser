/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_POLKADOT_POLKADOT_TX_META_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_POLKADOT_POLKADOT_TX_META_H_

#include <memory>
#include <optional>

#include "base/values.h"
#include "crux/components/crux_wallet/browser/polkadot/polkadot_transaction.h"
#include "crux/components/crux_wallet/browser/tx_meta.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"

namespace crux_wallet {

// Polkadot transaction metadata class
class PolkadotTxMeta : public TxMeta {
 public:
  PolkadotTxMeta();
  PolkadotTxMeta(const mojom::AccountIdPtr& from,
                 PolkadotTransaction tx,
                 const std::string& chain_id,
                 mojom::SwapInfoPtr swap_info,
                 std::optional<url::Origin> dapp_origin);
  ~PolkadotTxMeta() override;
  PolkadotTxMeta(const PolkadotTxMeta&) = delete;
  PolkadotTxMeta& operator=(const PolkadotTxMeta&) = delete;

  static std::unique_ptr<PolkadotTxMeta> MakeUnapproved(
      const mojom::AccountIdPtr& from,
      PolkadotTransaction tx,
      const std::string& chain_id,
      mojom::SwapInfoPtr swap_info,
      std::optional<url::Origin> dapp_origin);

  // TxMeta
  base::DictValue ToValue() const override;
  mojom::TransactionInfoPtr ToTransactionInfo() const override;
  mojom::CoinType GetCoinType() const override;

  void set_tx(PolkadotTransaction tx);
  PolkadotTransaction* tx();

 private:
  std::optional<PolkadotTransaction> tx_;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_POLKADOT_POLKADOT_TX_META_H_
