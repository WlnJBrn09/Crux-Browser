/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_SOLANA_TX_META_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_SOLANA_TX_META_H_

#include <memory>
#include <optional>
#include <utility>

#include "crux/components/crux_wallet/browser/solana_transaction.h"
#include "crux/components/crux_wallet/browser/tx_meta.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/crux_wallet_types.h"

namespace crux_wallet {

class SolanaTransaction;

class SolanaTxMeta : public TxMeta {
 public:
  SolanaTxMeta();
  SolanaTxMeta(const mojom::AccountIdPtr& from,
               std::unique_ptr<SolanaTransaction> tx);
  SolanaTxMeta(const mojom::AccountIdPtr& from,
               std::unique_ptr<SolanaTransaction> tx,
               const std::string& chain_id,
               mojom::SwapInfoPtr swap_info,
               std::optional<url::Origin> dapp_origin);
  SolanaTxMeta(const SolanaTxMeta&) = delete;
  ~SolanaTxMeta() override;
  bool operator==(const SolanaTxMeta&) const;

  static std::unique_ptr<SolanaTxMeta> MakeUnapproved(
      const mojom::AccountIdPtr& from,
      std::unique_ptr<SolanaTransaction> tx,
      const std::string& chain_id,
      mojom::SwapInfoPtr swap_info,
      std::optional<url::Origin> dapp_origin);

  // TxMeta
  base::DictValue ToValue() const override;
  mojom::TransactionInfoPtr ToTransactionInfo() const override;
  mojom::CoinType GetCoinType() const override;

  SolanaTransaction* tx() const { return tx_.get(); }
  SolanaSignatureStatus signature_status() const { return signature_status_; }

  void set_tx(std::unique_ptr<SolanaTransaction> tx) { tx_ = std::move(tx); }
  void set_signature_status(const SolanaSignatureStatus& signature_status) {
    signature_status_ = signature_status;
  }

  bool IsRetriable() const;

 private:
  std::unique_ptr<SolanaTransaction> tx_;
  // Status returned by getSignatureStatuses JSON-RPC call.
  SolanaSignatureStatus signature_status_;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_SOLANA_TX_META_H_
