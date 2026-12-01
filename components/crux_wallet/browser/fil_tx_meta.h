/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_FIL_TX_META_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_FIL_TX_META_H_

#include <memory>
#include <utility>

#include "crux/components/crux_wallet/browser/fil_transaction.h"
#include "crux/components/crux_wallet/browser/tx_meta.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"

namespace crux_wallet {

class FilTransaction;

class FilTxMeta : public TxMeta {
 public:
  FilTxMeta();
  FilTxMeta(const mojom::AccountIdPtr& from,
            std::unique_ptr<FilTransaction> tx);
  FilTxMeta(const mojom::AccountIdPtr& from,
            std::unique_ptr<FilTransaction> tx,
            const std::string& chain_id,
            mojom::SwapInfoPtr swap_info);
  FilTxMeta(const FilTxMeta&) = delete;
  FilTxMeta operator=(const FilTxMeta&) = delete;
  bool operator==(const FilTxMeta&) const;
  ~FilTxMeta() override;

  static std::unique_ptr<FilTxMeta> MakeUnapproved(
      const mojom::AccountIdPtr& from,
      std::unique_ptr<FilTransaction> tx,
      const std::string& chain_id,
      mojom::SwapInfoPtr swap_info);

  // TxMeta
  base::DictValue ToValue() const override;
  mojom::TransactionInfoPtr ToTransactionInfo() const override;
  mojom::CoinType GetCoinType() const override;

  FilTransaction* tx() const { return tx_.get(); }
  void set_tx(std::unique_ptr<FilTransaction> tx) { tx_ = std::move(tx); }

 private:
  std::unique_ptr<FilTransaction> tx_;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_FIL_TX_META_H_
