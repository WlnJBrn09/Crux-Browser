/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_BITCOIN_BITCOIN_TX_META_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_BITCOIN_BITCOIN_TX_META_H_

#include <memory>
#include <utility>

#include "crux/components/crux_wallet/browser/bitcoin/bitcoin_transaction.h"
#include "crux/components/crux_wallet/browser/tx_meta.h"

namespace crux_wallet {

class BitcoinTxMeta : public TxMeta {
 public:
  BitcoinTxMeta();
  BitcoinTxMeta(const mojom::AccountIdPtr& from,
                std::unique_ptr<BitcoinTransaction> tx);
  BitcoinTxMeta(const mojom::AccountIdPtr& from,
                std::unique_ptr<BitcoinTransaction> tx,
                const std::string& chain_id,
                mojom::SwapInfoPtr swap_info);
  ~BitcoinTxMeta() override;
  BitcoinTxMeta(const BitcoinTxMeta&) = delete;
  BitcoinTxMeta operator=(const BitcoinTxMeta&) = delete;
  bool operator==(const BitcoinTxMeta& other) const;

  static std::unique_ptr<BitcoinTxMeta> MakeUnapproved(
      const mojom::AccountIdPtr& from,
      std::unique_ptr<BitcoinTransaction> tx,
      const std::string& chain_id,
      mojom::SwapInfoPtr swap_info);

  // TxMeta
  base::DictValue ToValue() const override;
  mojom::TransactionInfoPtr ToTransactionInfo() const override;
  mojom::CoinType GetCoinType() const override;

  BitcoinTransaction* tx() const { return tx_.get(); }
  void set_tx(std::unique_ptr<BitcoinTransaction> tx) { tx_ = std::move(tx); }

 private:
  std::unique_ptr<BitcoinTransaction> tx_;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_BITCOIN_BITCOIN_TX_META_H_
