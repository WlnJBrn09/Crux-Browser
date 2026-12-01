// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_account/mock_crux_account_authentication.h"

namespace crux_account {

MockCruxAccountAuthentication::MockCruxAccountAuthentication() = default;
MockCruxAccountAuthentication::~MockCruxAccountAuthentication() = default;

mojo::PendingRemote<mojom::Authentication>
MockCruxAccountAuthentication::BindAndGetRemote() {
  return receiver_.BindNewPipeAndPassRemote();
}

}  // namespace crux_account
