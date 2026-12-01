/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_BITCOIN_BITCOIN_FETCH_RAW_TRANSACTIONS_TASK_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_BITCOIN_BITCOIN_FETCH_RAW_TRANSACTIONS_TASK_H_

#include <map>
#include <string>
#include <utility>
#include <vector>

#include "base/memory/raw_ref.h"
#include "base/memory/weak_ptr.h"
#include "base/types/expected.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/hash_utils.h"

namespace crux_wallet {

class BitcoinWalletService;

class FetchRawTransactionsTask {
 public:
  using FetchRawTransactionsTaskCallback = base::OnceCallback<void(
      base::expected<std::vector<std::vector<uint8_t>>, std::string>)>;

  FetchRawTransactionsTask(BitcoinWalletService& bitcoin_wallet_service,
                           const std::string& network_id,
                           const std::vector<SHA256HashArray>& txids);
  ~FetchRawTransactionsTask();

  void Start(FetchRawTransactionsTaskCallback callback);

 protected:
  void MaybeQueueRequests();

  void ScheduleWorkOnTask();
  void WorkOnTask();
  void OnGetTransactionRaw(
      SHA256HashArray txid,
      base::expected<std::vector<uint8_t>, std::string> raw_tx);

  const raw_ref<BitcoinWalletService> bitcoin_wallet_service_;
  std::string network_id_;
  std::vector<SHA256HashArray> txids_;
  bool requests_queued_ = false;
  uint32_t active_requests_ = 0;
  std::map<SHA256HashArray, std::vector<uint8_t>> raw_transactions_;

  std::optional<std::string> error_;
  FetchRawTransactionsTaskCallback callback_;
  base::WeakPtrFactory<FetchRawTransactionsTask> weak_ptr_factory_{this};
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_BITCOIN_BITCOIN_FETCH_RAW_TRANSACTIONS_TASK_H_
