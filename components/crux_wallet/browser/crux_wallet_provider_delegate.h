/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_PROVIDER_DELEGATE_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_PROVIDER_DELEGATE_H_

#include <optional>
#include <string>
#include <vector>

#include "base/functional/callback.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom-forward.h"
#include "crux/components/crux_wallet/common/mojom/crux_wallet_common.mojom-forward.h"
#include "url/origin.h"

namespace crux_wallet {

class CruxWalletProviderDelegate {
 public:
  using RequestPermissionsCallback = base::OnceCallback<void(
      mojom::RequestPermissionsError error,
      const std::optional<std::vector<std::string>>& allowed_accounts)>;

  CruxWalletProviderDelegate() = default;
  CruxWalletProviderDelegate(const CruxWalletProviderDelegate&) = delete;
  CruxWalletProviderDelegate& operator=(const CruxWalletProviderDelegate&) =
      delete;
  virtual ~CruxWalletProviderDelegate();

  virtual bool IsTabVisible() = 0;
  virtual void ShowPanel(const url::Origin& origin) = 0;
  virtual void ShowWalletBackup() = 0;
  virtual void UnlockWallet() = 0;
  virtual void WalletInteractionDetected() = 0;
  virtual void ShowAccountCreation(mojom::CoinType type,
                                   const url::Origin& origin) = 0;
  virtual void RequestPermissions(mojom::CoinType type,
                                  const std::vector<std::string>& accounts,
                                  const url::Origin& origin,
                                  RequestPermissionsCallback) = 0;
  virtual bool IsAccountAllowed(mojom::CoinType type,
                                const std::string& account) = 0;
  virtual std::optional<std::vector<std::string>> GetAllowedAccounts(
      mojom::CoinType type,
      const std::vector<std::string>& accounts) = 0;
  virtual bool IsPermissionDenied(mojom::CoinType type) = 0;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_PROVIDER_DELEGATE_H_
