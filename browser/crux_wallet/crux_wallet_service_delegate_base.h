/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_SERVICE_DELEGATE_BASE_H_
#define CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_SERVICE_DELEGATE_BASE_H_

#include <string>

#include "base/auto_reset.h"
#include "base/files/file_path.h"
#include "base/memory/raw_ptr.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service_delegate.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"

namespace content {
class BrowserContext;
}

namespace url {
class Origin;
}

namespace crux_wallet {

// Shared CruxWalletServiceDelegate implementation between Desktop and Android.
class CruxWalletServiceDelegateBase : public CruxWalletServiceDelegate {
 public:
  explicit CruxWalletServiceDelegateBase(content::BrowserContext* context);
  CruxWalletServiceDelegateBase(const CruxWalletServiceDelegateBase&) =
      delete;
  CruxWalletServiceDelegateBase& operator=(
      const CruxWalletServiceDelegateBase&) = delete;
  ~CruxWalletServiceDelegateBase() override;

  // Delegates created in scope of returned object will have wallet autolock
  // disabled.
  static base::AutoReset<bool> GetScopedDisableAutolockForTesting();

  bool HasPermission(mojom::CoinType coin,
                     const url::Origin& origin,
                     const std::string& account) override;
  bool ResetPermission(mojom::CoinType coin,
                       const url::Origin& origin,
                       const std::string& account) override;
  void ResetPermissionsForAccount(mojom::CoinType coin,
                                  const std::string& account) override;
  bool IsPermissionDenied(mojom::CoinType coin,
                          const url::Origin& origin) override;
  void ResetAllPermissions() override;

  base::FilePath GetWalletBaseDirectory() override;

  bool IsPrivateWindow() override;

  bool IsAutolockEnabled() override;

 protected:
  base::FilePath wallet_base_directory_;
  bool is_private_window_ = false;
  raw_ptr<content::BrowserContext> context_ = nullptr;
};

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_SERVICE_DELEGATE_BASE_H_
