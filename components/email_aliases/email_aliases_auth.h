/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_EMAIL_ALIASES_EMAIL_ALIASES_AUTH_H_
#define CRUX_COMPONENTS_EMAIL_ALIASES_EMAIL_ALIASES_AUTH_H_

#include "base/functional/callback.h"
#include "base/functional/callback_helpers.h"
#include "crux/components/crux_account/mojom/crux_account.mojom.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "mojo/public/cpp/bindings/remote.h"

namespace email_aliases {

class EmailAliasesAuth : public crux_account::mojom::AuthenticationObserver {
 public:
  using OnChangedCallback = base::RepeatingClosure;

  explicit EmailAliasesAuth(
      mojo::PendingRemote<crux_account::mojom::Authentication>
          crux_account_auth,
      OnChangedCallback on_changed);
  ~EmailAliasesAuth() override;

  bool IsAuthenticated() const;
  std::string GetAuthEmail() const;
  void GetServiceToken(
      crux_account::mojom::Authentication::GetServiceTokenCallback callback);

 private:
  void OnDisconnect();

  // crux_account::mojom::AuthenticationObserver:
  void OnAccountStateChanged(
      crux_account::mojom::AccountStatePtr state) override;

  mojo::Remote<crux_account::mojom::Authentication> crux_account_auth_;

  OnChangedCallback on_changed_;

  std::string auth_email_;

  mojo::Receiver<crux_account::mojom::AuthenticationObserver> receiver_{this};
};

}  // namespace email_aliases

#endif  // CRUX_COMPONENTS_EMAIL_ALIASES_EMAIL_ALIASES_AUTH_H_
