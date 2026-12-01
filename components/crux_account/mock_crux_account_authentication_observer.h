// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_ACCOUNT_MOCK_CRUX_ACCOUNT_AUTHENTICATION_OBSERVER_H_
#define CRUX_COMPONENTS_CRUX_ACCOUNT_MOCK_CRUX_ACCOUNT_AUTHENTICATION_OBSERVER_H_

#include "crux/components/crux_account/mojom/crux_account.mojom.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "testing/gmock/include/gmock/gmock.h"

namespace crux_account {

class MockCruxAccountAuthenticationObserver
    : public mojom::AuthenticationObserver {
 public:
  MockCruxAccountAuthenticationObserver();
  ~MockCruxAccountAuthenticationObserver() override;

  MOCK_METHOD(void,
              OnAccountStateChanged,
              (mojom::AccountStatePtr state),
              (override));

  mojo::PendingRemote<mojom::AuthenticationObserver> BindAndGetRemote();

  void FlushForTesting();

 private:
  mojo::Receiver<mojom::AuthenticationObserver> receiver_{this};
};

}  // namespace crux_account

#endif  // CRUX_COMPONENTS_CRUX_ACCOUNT_MOCK_CRUX_ACCOUNT_AUTHENTICATION_OBSERVER_H_
