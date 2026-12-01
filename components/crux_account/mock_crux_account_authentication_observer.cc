// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_account/mock_crux_account_authentication_observer.h"

namespace crux_account {

MockCruxAccountAuthenticationObserver::
    MockCruxAccountAuthenticationObserver() = default;
MockCruxAccountAuthenticationObserver::
    ~MockCruxAccountAuthenticationObserver() = default;

mojo::PendingRemote<mojom::AuthenticationObserver>
MockCruxAccountAuthenticationObserver::BindAndGetRemote() {
  return receiver_.BindNewPipeAndPassRemote();
}

void MockCruxAccountAuthenticationObserver::FlushForTesting() {
  receiver_.FlushForTesting();
}

}  // namespace crux_account
