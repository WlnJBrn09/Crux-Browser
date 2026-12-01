/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_RESOLVE_BALANCE_TASK_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_RESOLVE_BALANCE_TASK_H_

#include <optional>
#include <string>

#include "base/memory/raw_ref.h"
#include "base/types/expected.h"
#include "crux/components/crux_wallet/browser/zcash/zcash_wallet_service.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/zcash_utils.h"

namespace crux_wallet {

class ZCashResolveBalanceTask {
 public:
  using ZCashResolveBalanceTaskCallback = base::OnceCallback<void(
      base::expected<mojom::ZCashBalancePtr, std::string>)>;
  ZCashResolveBalanceTask(base::PassKey<ZCashWalletService> pass_key,
                          ZCashWalletService& zcash_wallet_service,
                          ZCashActionContext context);
  ~ZCashResolveBalanceTask();

  void Start(ZCashResolveBalanceTaskCallback callback);

 private:
  void ScheduleWorkOnTask();
  void WorkOnTask();

  void OnDiscoveryDoneForBalance(
      ZCashWalletService::RunDiscoveryResult discovery_result);

  void OnUtxosResolvedForBalance(
      base::expected<ZCashWalletService::UtxoMap, std::string> result);

  void OnGetSpendableNotes(
      OrchardPool pool,
      base::expected<std::optional<OrchardSyncState::SpendableNotesBundle>,
                     OrchardStorage::Error> result);

  void CreateBalance();

  const raw_ref<ZCashWalletService> zcash_wallet_service_;  // Owns this
  ZCashActionContext context_;
  ZCashResolveBalanceTaskCallback callback_;

  std::optional<std::string> error_;
  std::optional<ZCashWalletService::RunDiscoveryResult> discovery_result_;
  std::optional<ZCashWalletService::UtxoMap> utxo_map_;
  std::optional<mojom::ZCashBalancePtr> result_;

  std::optional<OrchardSyncState::SpendableNotesBundle> orchard_notes_result_;
  std::optional<OrchardSyncState::SpendableNotesBundle> ironwood_notes_result_;

  base::WeakPtrFactory<ZCashResolveBalanceTask> weak_ptr_factory_{this};
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_RESOLVE_BALANCE_TASK_H_
