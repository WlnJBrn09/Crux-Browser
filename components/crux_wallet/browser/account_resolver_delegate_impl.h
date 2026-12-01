/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ACCOUNT_RESOLVER_DELEGATE_IMPL_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ACCOUNT_RESOLVER_DELEGATE_IMPL_H_

#include <string>

#include "crux/components/crux_wallet/browser/account_resolver_delegate.h"
#include "crux/components/crux_wallet/browser/keyring_service.h"

namespace crux_wallet {

class AccountResolverDelegateImpl : public AccountResolverDelegate {
 public:
  explicit AccountResolverDelegateImpl(KeyringService& keyring_service);

  mojom::AccountIdPtr ResolveAccountId(
      const std::string* from_account_id,
      const std::string* from_address) override;
  bool ValidateAccountId(const mojom::AccountIdPtr& account_id) override;
  std::optional<std::string> ResolveAddress(
      const mojom::AccountIdPtr& account_id) override;

 private:
  raw_ref<KeyringService> keyring_service_;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ACCOUNT_RESOLVER_DELEGATE_IMPL_H_
