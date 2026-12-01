/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_POLKADOT_POLKADOT_PROVIDER_IMPL_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_POLKADOT_POLKADOT_PROVIDER_IMPL_H_

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "base/memory/raw_ref.h"
#include "base/memory/weak_ptr.h"
#include "crux/components/crux_wallet/browser/crux_wallet_provider_delegate.h"
#include "crux/components/crux_wallet/browser/keyring_service_observer_base.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "mojo/public/cpp/bindings/unique_receiver_set.h"
#include "url/origin.h"

namespace crux_wallet {

class KeyringService;
class PolkadotWalletService;

// Backs `window.injectedWeb3['crux-wallet']`. `enable()` is the permission
// gate: it resolves to a `PolkadotApi` once the origin holds the Polkadot dapp
// permission for an account, having prompted the user to pick one if needed.
// https://github.com/polkadot-js/extension#injection-information
class PolkadotProviderImpl final : public mojom::PolkadotProvider,
                                   public KeyringServiceObserverBase {
 public:
  using CruxWalletProviderDelegateFactory =
      base::RepeatingCallback<std::unique_ptr<CruxWalletProviderDelegate>()>;

  PolkadotProviderImpl(KeyringService& keyring_service,
                       PolkadotWalletService& polkadot_wallet_service,
                       CruxWalletProviderDelegateFactory delegate_factory,
                       const url::Origin& origin);
  ~PolkadotProviderImpl() override;
  PolkadotProviderImpl(const PolkadotProviderImpl&) = delete;
  PolkadotProviderImpl& operator=(const PolkadotProviderImpl&) = delete;

  // mojom::PolkadotProvider
  void Enable(EnableCallback callback) override;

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

  PermissionCheckResult EvaluatePermissionsState(
      std::vector<std::string>& allowed_accounts);

  void RequestPolkadotPermissions(EnableCallback callback,
                                  const url::Origin& origin);

  void OnRequestPolkadotPermissions(
      EnableCallback callback,
      mojom::RequestPermissionsError error,
      const std::optional<std::vector<std::string>>& allowed_accounts);

  // KeyringServiceObserverBase:
  void Unlocked() override;

  KeyringService* keyring_service();
  PolkadotWalletService* polkadot_wallet_service();

  const raw_ref<KeyringService> keyring_service_;
  const raw_ref<PolkadotWalletService> polkadot_wallet_service_;
  CruxWalletProviderDelegateFactory delegate_factory_;
  std::unique_ptr<CruxWalletProviderDelegate> delegate_;
  const url::Origin origin_;

  // Held while waiting for the user to unlock the wallet.
  EnableCallback pending_request_permissions_callback_;
  url::Origin pending_request_permissions_origin_;
  bool account_creation_shown_ = false;

  mojo::Receiver<mojom::KeyringServiceObserver> keyring_observer_receiver_{
      this};

  mojo::UniqueReceiverSet<mojom::PolkadotApi> polkadot_api_receivers_;

  base::WeakPtrFactory<PolkadotProviderImpl> weak_ptr_factory_{this};
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_POLKADOT_POLKADOT_PROVIDER_IMPL_H_
