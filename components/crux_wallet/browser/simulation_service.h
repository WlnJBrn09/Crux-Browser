/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_SIMULATION_SERVICE_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_SIMULATION_SERVICE_H_

#include <string>

#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "crux/components/api_request_helper/api_request_helper.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "mojo/public/cpp/bindings/receiver_set.h"
#include "url/gurl.h"

namespace network {

class SharedURLLoaderFactory;

}  // namespace network

namespace crux_wallet {

class CruxWalletService;

class SimulationService : public mojom::SimulationService {
 public:
  using APIRequestResult = api_request_helper::APIRequestResult;

  SimulationService(
      scoped_refptr<network::SharedURLLoaderFactory> url_loader_factory,
      CruxWalletService* crux_wallet_service);
  ~SimulationService() override;
  SimulationService(const SimulationService&) = delete;
  SimulationService& operator=(const SimulationService&) = delete;

  void Bind(mojo::PendingReceiver<mojom::SimulationService> receiver);

  static GURL GetScanMessageURL(const std::string& chain_id,
                                mojom::CoinType coin,
                                const std::string& language);

  static GURL GetScanTransactionURL(const std::string& chain_id,
                                    mojom::CoinType coin,
                                    const std::string& language);

  void HasTransactionScanSupport(
      mojom::ChainIdPtr chain_id,
      HasTransactionScanSupportCallback callback) override;

  void HasMessageScanSupport(mojom::ChainIdPtr chain_id,
                             HasMessageScanSupportCallback callback) override;

  void ScanEVMTransaction(const std::string& tx_meta_id,
                          const std::string& language,
                          ScanEVMTransactionCallback callback) override;
  void ScanSolanaTransaction(const std::string& tx_meta_id,
                             const std::string& language,
                             ScanSolanaTransactionCallback callback) override;
  void ScanSignSolTransactionsRequest(
      int32_t id,
      const std::string& language,
      ScanSignSolTransactionsRequestCallback callback) override;

 private:
  friend class SimulationServiceUnitTest;

  std::optional<std::string> CanScanTransaction(const std::string& chain_id,
                                                mojom::CoinType coin);

  void ScanEVMTransactionInternal(mojom::TransactionInfoPtr tx_info,
                                  const std::string& language,
                                  ScanEVMTransactionCallback callback);
  void ScanSolanaTransactionInternal(mojom::TransactionInfoPtr tx_info,
                                     const std::string& language,
                                     ScanSolanaTransactionCallback callback);
  void ScanSignSolTransactionsRequestInternal(
      mojom::SignSolTransactionsRequestPtr request,
      const std::string& language,
      ScanSignSolTransactionsRequestCallback callback);

  void OnScanEVMTransaction(ScanEVMTransactionCallback callback,
                            const std::string& user_account,
                            APIRequestResult api_request_result);

  void ContinueScanSolanaTransaction(mojom::TransactionInfoPtr tx_info,
                                     const std::string& language,
                                     ScanSolanaTransactionCallback callback,
                                     const std::string& latest_blockhash,
                                     uint64_t last_valid_block_height,
                                     mojom::SolanaProviderError error,
                                     const std::string& error_message);

  void ContinueScanSignSolTransactionsRequest(
      mojom::SignSolTransactionsRequestPtr request,
      const std::string& language,
      ScanSignSolTransactionsRequestCallback callback,
      const std::string& latest_blockhash,
      uint64_t last_valid_block_height,
      mojom::SolanaProviderError error,
      const std::string& error_message);

  void OnScanSolanaTransaction(ScanSolanaTransactionCallback callback,
                               const std::string& user_account,
                               APIRequestResult api_request_result);

  mojom::AccountInfoPtr FindAccount(const mojom::AccountIdPtr& account_id);

  api_request_helper::APIRequestHelper api_request_helper_;
  raw_ptr<CruxWalletService> crux_wallet_service_ = nullptr;
  mojo::ReceiverSet<mojom::SimulationService> receivers_;
  base::WeakPtrFactory<SimulationService> weak_ptr_factory_{this};
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_SIMULATION_SERVICE_H_
