/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_PROVIDER_DELEGATE_IMPL_H_
#define CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_PROVIDER_DELEGATE_IMPL_H_

#include <optional>
#include <string>
#include <vector>

#include "base/memory/weak_ptr.h"
#include "crux/components/crux_wallet/browser/crux_wallet_provider_delegate.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom-forward.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "content/public/browser/global_routing_id.h"
#include "content/public/browser/web_contents_observer.h"

static_assert(BUILDFLAG(ENABLE_CRUX_WALLET));
namespace content {
class WebContents;
}  // namespace content

namespace crux_wallet {

class CruxWalletProviderDelegateImpl : public CruxWalletProviderDelegate,
                                        public content::WebContentsObserver {
 public:
  explicit CruxWalletProviderDelegateImpl(
      content::WebContents* web_contents,
      content::GlobalRenderFrameHostId render_frame_host_id);
  CruxWalletProviderDelegateImpl(const CruxWalletProviderDelegateImpl&) =
      delete;
  CruxWalletProviderDelegateImpl& operator=(
      const CruxWalletProviderDelegateImpl&) = delete;
  ~CruxWalletProviderDelegateImpl() override;

  bool IsTabVisible() override;
  void ShowPanel(const url::Origin& origin) override;
  void ShowWalletBackup() override;
  void UnlockWallet() override;
  void WalletInteractionDetected() override;
  void ShowAccountCreation(mojom::CoinType type,
                           const url::Origin& origin) override;
  std::optional<std::vector<std::string>> GetAllowedAccounts(
      mojom::CoinType type,
      const std::vector<std::string>& accounts) override;
  void RequestPermissions(mojom::CoinType type,
                          const std::vector<std::string>& accounts,
                          const url::Origin& origin,
                          RequestPermissionsCallback callback) override;
  bool IsAccountAllowed(mojom::CoinType type,
                        const std::string& account) override;
  bool IsPermissionDenied(mojom::CoinType type) override;

 private:
  const content::GlobalRenderFrameHostId host_id_;
  base::WeakPtrFactory<CruxWalletProviderDelegateImpl> weak_ptr_factory_{this};
};

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_PROVIDER_DELEGATE_IMPL_H_
