// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_COMPLETE_TRANSACTION_TASK_V5_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_COMPLETE_TRANSACTION_TASK_V5_H_

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "crux/components/crux_wallet/browser/internal/orchard_bundle_manager.h"
#include "crux/components/crux_wallet/browser/internal/orchard_storage/orchard_storage.h"
#include "crux/components/crux_wallet/browser/zcash/zcash_action_context.h"
#include "crux/components/crux_wallet/browser/zcash/zcash_transaction.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"

namespace crux_wallet {

class KeyringService;
class ZCashWalletService;

// Completes a v5 transaction by signing transparent inputs and generating the
// Orchard part (if needed).
class ZCashCompleteTransactionTaskV5 {
 public:
  using ZCashCompleteTransactionTaskV5Callback =
      base::OnceCallback<void(base::expected<ZCashTransaction, std::string>)>;
  ZCashCompleteTransactionTaskV5(base::PassKey<ZCashWalletService> pass_key,
                                 ZCashWalletService& zcash_wallet_service,
                                 ZCashActionContext context,
                                 KeyringService& keyring_service,
                                 const ZCashTransaction& transaction);
  ~ZCashCompleteTransactionTaskV5();

  void Start(ZCashCompleteTransactionTaskV5Callback callback);

 private:
  static std::unique_ptr<OrchardBundleManager> ApplyOrchardSignatures(
      std::unique_ptr<OrchardBundleManager> orchard_bundle_manager,
      std::array<uint8_t, kZCashDigestSize> sighash);

  void ScheduleWorkOnTask();
  void WorkOnTask();

  void GetLightdInfo();
  void OnGetLightdInfo(
      base::expected<zcash::mojom::LightdInfoPtr, std::string> result);

  void GetLatestBlock();
  void OnGetLatestBlockHeight(
      base::expected<zcash::mojom::BlockIDPtr, std::string> result);

  void CalculateWitness();
  void OnWitnessCalculateResult(
      base::expected<std::vector<OrchardInput>, OrchardStorage::Error> result);

  void GetTreeState();
  void OnGetTreeState(
      base::expected<zcash::mojom::TreeStatePtr, std::string> result);

  void SignOrchardPart();
  void OnSignOrchardPartComplete(
      std::unique_ptr<OrchardBundleManager> orchard_bundle_manager);

  void SignTransparentPart();

  raw_ref<ZCashWalletService> zcash_wallet_service_;
  ZCashActionContext context_;
  raw_ref<KeyringService> keyring_service_;
  ZCashTransaction transaction_;
  ZCashCompleteTransactionTaskV5Callback callback_;

  std::optional<std::string> error_;
  std::optional<uint32_t> consensus_branch_id_;
  std::optional<uint32_t> chain_tip_height_;

  std::optional<std::vector<OrchardInput>> witness_inputs_;
  std::optional<zcash::mojom::TreeStatePtr> anchor_tree_state_;

  base::WeakPtrFactory<ZCashCompleteTransactionTaskV5> weak_ptr_factory_{this};
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_COMPLETE_TRANSACTION_TASK_V5_H_
