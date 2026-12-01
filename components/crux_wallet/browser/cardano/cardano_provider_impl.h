/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_PROVIDER_IMPL_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_PROVIDER_IMPL_H_

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "base/memory/raw_ref.h"
#include "base/memory/weak_ptr.h"
#include "crux/components/crux_wallet/browser/crux_wallet_provider_delegate.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/keyring_service_observer_base.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "mojo/public/cpp/bindings/unique_receiver_set.h"
#include "url/origin.h"

namespace crux_wallet {

class CardanoProviderImpl final : public mojom::CardanoProvider,
                                  public KeyringServiceObserverBase {
 public:
  using CruxWalletProviderDelegateFactory =
      base::RepeatingCallback<std::unique_ptr<CruxWalletProviderDelegate>()>;

  CardanoProviderImpl(const CardanoProviderImpl&) = delete;
  CardanoProviderImpl& operator=(const CardanoProviderImpl&) = delete;
  CardanoProviderImpl(CruxWalletService& crux_wallet_service,
                      CruxWalletProviderDelegateFactory delegate_factory,
                      const url::Origin& dapp_origin);
  ~CardanoProviderImpl() override;

  // mojom::CardanoProvider
  void Enable(EnableCallback callback) override;
  void IsEnabled(IsEnabledCallback callback) override;

 private:
  enum class PermissionCheckResult {
    kTabInactive,
    kDeniedGlobally,
    kWalletNotCreated,
    kNoAccounts,
    kWalletLocked,
    kGetAllowedAccountsFailed,
    kHasAllowedAccounts,
    kNeedsPermissionRequest
  };

  friend class CardanoProviderImplUnitTest;

  PermissionCheckResult EvaluatePermissionsState(
      std::vector<std::string>& allowed_accounts);

  mojom::AccountIdPtr GetAllowedSelectedAccount();

  CruxWalletProviderDelegate* delegate();

  // KeyringServiceObserverBase:
  void Locked() override;
  void Unlocked() override;
  void SelectedDappAccountChanged(mojom::CoinType coin,
                                  mojom::AccountInfoPtr account) override;

  void RequestCardanoPermissions(EnableCallback callback);

  void OnRequestCardanoPermissions(
      EnableCallback callback,
      mojom::RequestPermissionsError error,
      const std::optional<std::vector<std::string>>& allowed_accounts);

  raw_ref<CruxWalletService> crux_wallet_service_;
  CruxWalletProviderDelegateFactory delegate_factory_;
  std::unique_ptr<CruxWalletProviderDelegate> delegate_;
  const url::Origin dapp_origin_;

  EnableCallback pending_request_cardano_permissions_callback_;
  bool wallet_page_shown_ = false;

  mojo::Receiver<mojom::KeyringServiceObserver> keyring_observer_receiver_{
      this};

  mojo::UniqueReceiverSet<mojom::CardanoApi> cardano_api_receivers_;

  base::WeakPtrFactory<CardanoProviderImpl> weak_ptr_factory_{this};
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_PROVIDER_IMPL_H_
