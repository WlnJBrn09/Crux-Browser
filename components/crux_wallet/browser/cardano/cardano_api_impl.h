/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_API_IMPL_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_API_IMPL_H_

#include <memory>
#include <string>
#include <vector>

#include "crux/components/crux_wallet/browser/crux_wallet_provider_delegate.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/cardano/cardano_rpc_schema.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "url/origin.h"

namespace crux_wallet {

class CruxWalletProviderDelegate;

class CardanoApiImpl final : public mojom::CardanoApi {
 public:
  CardanoApiImpl(CruxWalletService& crux_wallet_service,
                 std::unique_ptr<CruxWalletProviderDelegate> delegate,
                 mojom::AccountIdPtr selected_account,
                 const url::Origin& dapp_origin);
  ~CardanoApiImpl() override;

  void GetNetworkId(GetNetworkIdCallback callback) override;
  void GetUsedAddresses(GetUsedAddressesCallback callback) override;
  void GetUnusedAddresses(GetUnusedAddressesCallback callback) override;
  void GetChangeAddress(GetChangeAddressCallback callback) override;
  void GetRewardAddresses(GetRewardAddressesCallback callback) override;
  void GetBalance(GetBalanceCallback callback) override;
  void GetUtxos(const std::optional<std::string>& amount_cbor,
                mojom::CardanoProviderPaginationPtr paginate,
                GetUtxosCallback callback) override;
  void SignTx(const std::string& tx_cbor,
              bool partial_sign,
              SignTxCallback callback) override;
  void SubmitTx(const std::string& signed_tx_cbor,
                SubmitTxCallback callback) override;
  void SignData(const std::string& address,
                const std::string& payload_hex,
                SignDataCallback callback) override;
  void GetCollateral(const std::string& amount,
                     GetCollateralCallback callback) override;

 private:
  friend class CardanoApiImplTest;

  void OnSignMessageRequestProcessed(const mojom::AccountIdPtr& account_id,
                                     const mojom::CardanoKeyIdPtr& key_id,
                                     const std::vector<uint8_t>& message,
                                     SignDataCallback callback,
                                     bool approved,
                                     mojom::EthereumSignatureBytesPtr signature,
                                     const std::optional<std::string>& error);

  void OnGetUtxosForBalance(
      GetBalanceCallback callback,
      base::expected<cardano_rpc::UnspentOutputs, std::string> all_utxos);
  void OnGetUtxos(
      std::optional<cardano_rpc::CoinValue> required_coin_value,
      mojom::CardanoProviderPaginationPtr paginate,
      GetUtxosCallback callback,
      base::expected<cardano_rpc::UnspentOutputs, std::string> all_utxos);
  void OnSubmitTx(SubmitTxCallback callback,
                  base::expected<std::string, std::string> txid);
  void OnGetUtxosForSignTx(
      CardanoTxDecoder::DecodedTx decoded_tx,
      bool partial_sign,
      SignTxCallback callback,
      base::expected<cardano_rpc::UnspentOutputs, std::string>);

  mojom::CardanoProviderErrorBundlePtr CheckSelectedAccountValid();

  void OnAddUnapprovedTransaction(SubmitTxCallback callback,
                                  bool success,
                                  const std::string& tx_meta_id,
                                  const std::string& error_message);

  bool InsertKnowInputAddresses(const cardano_rpc::UnspentOutputs& utxos,
                                CardanoTxDecoder::SerializableTx& transaction,
                                bool partial_sign);

  void OnSignTransactionRequestProcessed(
      CardanoTxDecoder::DecodedTx decoded_tx,
      base::flat_set<mojom::CardanoKeyIdPtr> payment_key_ids,
      SignTxCallback callback,
      bool approved,
      const std::optional<std::string>& error);

  mojom::SignCardanoTransactionRequestPtr MakeSignCardanoTransactionRequest(
      const CardanoTxDecoder::DecodedTx& decoded_tx,
      const cardano_rpc::UnspentOutputs& utxos);
  base::flat_set<mojom::CardanoKeyIdPtr> GetPaymentKeyIds(
      const CardanoTxDecoder::SerializableTx& tx,
      const cardano_rpc::UnspentOutputs& utxos,
      bool partial_sign);

  CruxWalletProviderDelegate* delegate();

  raw_ref<CruxWalletService> crux_wallet_service_;
  std::unique_ptr<CruxWalletProviderDelegate> delegate_;
  mojom::AccountIdPtr selected_account_;
  const url::Origin dapp_origin_;

  base::WeakPtrFactory<CardanoApiImpl> weak_ptr_factory_{this};
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_API_IMPL_H_
