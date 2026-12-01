// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_CREATE_TRANSPARENT_TO_IRONWOOD_TRANSACTION_TASK_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_CREATE_TRANSPARENT_TO_IRONWOOD_TRANSACTION_TASK_H_

#include <optional>
#include <string>
#include <variant>

#include "base/memory/raw_ref.h"
#include "crux/components/crux_wallet/browser/internal/orchard_sync_state.h"
#include "crux/components/crux_wallet/browser/zcash/zcash_action_context.h"
#include "crux/components/crux_wallet/browser/zcash/zcash_wallet_service.h"
#include "crux/components/crux_wallet/common/zcash_utils.h"

namespace crux_wallet {

// Creates a v6 transaction: spends transparent UTXOs, outputs to the
// Ironwood pool.
class ZCashCreateTransparentToIronwoodTransactionTask {
 public:
  using CreateTransactionCallback =
      ZCashWalletService::CreateTransactionCallback;

  ZCashCreateTransparentToIronwoodTransactionTask(
      std::variant<
          base::PassKey<
              class ZCashCreateTransparentToIronwoodTransactionTaskTest>,
          base::PassKey<ZCashWalletService>> pass_key,
      ZCashWalletService& zcash_wallet_service,
      ZCashActionContext context,
      const OrchardAddrRawPart& receiver,
      std::optional<OrchardMemo> memo,
      uint64_t amount);

  virtual ~ZCashCreateTransparentToIronwoodTransactionTask();

  void Start(CreateTransactionCallback callback);

 private:
  void ScheduleWorkOnTask();
  void WorkOnTask();

  void GetAllUtxos();
  void OnGetUtxos(
      base::expected<ZCashWalletService::UtxoMap, std::string> utxo_map);

  void GetLatestBlock();
  void OnGetLatestBlockHeight(
      base::expected<zcash::mojom::BlockIDPtr, std::string> result);

  void GetChangeAddress();
  void OnGetChangeAddress(
      base::expected<mojom::ZCashAddressPtr, std::string> result);

  void CreateTransaction();

  raw_ref<ZCashWalletService> zcash_wallet_service_;
  ZCashActionContext context_;
  OrchardAddrRawPart receiver_;
  std::optional<OrchardMemo> memo_;
  uint64_t amount_;
  ZCashWalletService::CreateTransactionCallback callback_;

  std::optional<std::string> error_;
  std::optional<ZCashWalletService::UtxoMap> utxo_map_;
  std::optional<uint32_t> chain_tip_height_;
  mojom::ZCashAddressPtr change_address_;
  std::optional<ZCashTransaction> transaction_;

  base::WeakPtrFactory<ZCashCreateTransparentToIronwoodTransactionTask>
      weak_ptr_factory_{this};
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_CREATE_TRANSPARENT_TO_IRONWOOD_TRANSACTION_TASK_H_
