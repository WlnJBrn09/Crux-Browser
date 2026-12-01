/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_SERVICE_DELEGATE_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_SERVICE_DELEGATE_H_

#include <memory>
#include <string>

#include "base/functional/callback.h"
#include "base/types/expected.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/crux_wallet_types.h"
#include "url/origin.h"

namespace content {
class BrowserContext;
}

namespace crux_wallet {

class CruxWalletServiceDelegate {
 public:
  using IsExternalWalletInstalledCallback = base::OnceCallback<void(bool)>;
  using IsExternalWalletInitializedCallback = base::OnceCallback<void(bool)>;
  using GetImportInfoCallback =
      base::OnceCallback<void(base::expected<ImportInfo, ImportError>)>;
  using GetWebSitesWithPermissionCallback =
      mojom::CruxWalletService::GetWebSitesWithPermissionCallback;
  using ResetWebSitePermissionCallback =
      mojom::CruxWalletService::ResetWebSitePermissionCallback;

  CruxWalletServiceDelegate() = default;
  CruxWalletServiceDelegate(const CruxWalletServiceDelegate&) = delete;
  CruxWalletServiceDelegate& operator=(const CruxWalletServiceDelegate&) =
      delete;
  virtual ~CruxWalletServiceDelegate() = default;

  virtual void IsExternalWalletInstalled(mojom::ExternalWalletType,
                                         IsExternalWalletInstalledCallback);
  virtual void IsExternalWalletInitialized(mojom::ExternalWalletType,
                                           IsExternalWalletInitializedCallback);
  virtual void GetImportInfoFromExternalWallet(mojom::ExternalWalletType type,
                                               const std::string& password,
                                               GetImportInfoCallback callback);
  virtual bool AddPermission(mojom::CoinType coin,
                             const url::Origin& origin,
                             const std::string& account);
  virtual bool HasPermission(mojom::CoinType coin,
                             const url::Origin& origin,
                             const std::string& account);
  virtual bool ResetPermission(mojom::CoinType coin,
                               const url::Origin& origin,
                               const std::string& account);
  virtual void ResetPermissionsForAccount(mojom::CoinType coin,
                                          const std::string& account);
  virtual bool IsPermissionDenied(mojom::CoinType coin,
                                  const url::Origin& origin);
  virtual void ResetAllPermissions() {}
  virtual void GetWebSitesWithPermission(
      mojom::CoinType coin,
      GetWebSitesWithPermissionCallback callback);
  virtual void ResetWebSitePermission(mojom::CoinType coin,
                                      const std::string& formed_website,
                                      ResetWebSitePermissionCallback callback);

  virtual void ClearWalletUIStoragePartition();

  virtual base::FilePath GetWalletBaseDirectory() = 0;

  virtual bool IsPrivateWindow() = 0;

  virtual void DisplayTxNotification(mojom::TransactionStatus status,
                                     const std::string& account_name,
                                     const std::string& tx_id,
                                     const GURL& tx_url);

  // Must return true in production. Might return false in tests to disable
  // autolock functionality.
  virtual bool IsAutolockEnabled() = 0;

  static std::unique_ptr<CruxWalletServiceDelegate> Create(
      content::BrowserContext* browser_context);
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_SERVICE_DELEGATE_H_
