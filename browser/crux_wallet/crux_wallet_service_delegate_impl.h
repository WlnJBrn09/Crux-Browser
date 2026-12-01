/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_SERVICE_DELEGATE_IMPL_H_
#define CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_SERVICE_DELEGATE_IMPL_H_

#include <memory>
#include <string>

#include "base/containers/flat_map.h"
#include "base/memory/weak_ptr.h"
#include "crux/browser/crux_wallet/crux_wallet_service_delegate_base.h"
#include "crux/browser/crux_wallet/external_wallets_importer.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service_delegate.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"

namespace content {
class BrowserContext;
}  // namespace content

namespace crux_wallet {

class CruxWalletServiceDelegateImpl : public CruxWalletServiceDelegateBase {
 public:
  explicit CruxWalletServiceDelegateImpl(content::BrowserContext* context);
  CruxWalletServiceDelegateImpl(const CruxWalletServiceDelegateImpl&) =
      delete;
  CruxWalletServiceDelegateImpl& operator=(
      const CruxWalletServiceDelegateImpl&) = delete;
  ~CruxWalletServiceDelegateImpl() override;

  // CruxWalletServiceDelegateBase:
  void IsExternalWalletInstalled(mojom::ExternalWalletType,
                                 IsExternalWalletInstalledCallback) override;
  void IsExternalWalletInitialized(
      mojom::ExternalWalletType,
      IsExternalWalletInitializedCallback) override;
  void GetImportInfoFromExternalWallet(mojom::ExternalWalletType type,
                                       const std::string& password,
                                       GetImportInfoCallback callback) override;

  void ClearWalletUIStoragePartition() override;

  void DisplayTxNotification(crux_wallet::mojom::TransactionStatus status,
                             const std::string& account_name,
                             const std::string& tx_id,
                             const GURL& tx_url) override;

 private:
  friend class CruxWalletServiceDelegateImplUnitTest;

  void ContinueIsExternalWalletInitialized(mojom::ExternalWalletType type,
                                           IsExternalWalletInitializedCallback,
                                           bool init_success);
  void ContinueGetImportInfoFromExternalWallet(mojom::ExternalWalletType type,
                                               const std::string& password,
                                               GetImportInfoCallback callback,
                                               bool init_success);

  base::flat_map<mojom::ExternalWalletType,
                 std::unique_ptr<ExternalWalletsImporter>>
      importers_;

  base::WeakPtrFactory<CruxWalletServiceDelegateImpl> weak_ptr_factory_{this};
};

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_SERVICE_DELEGATE_IMPL_H_
