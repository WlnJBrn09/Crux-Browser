/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_wallet/browser/bitcoin/bitcoin_base_keyring.h"

#include "base/check.h"
#include "crux/components/crux_wallet/common/common_utils.h"

namespace crux_wallet {

BitcoinBaseKeyring::BitcoinBaseKeyring(mojom::KeyringId keyring_id)
    : keyring_id_(keyring_id) {
  CHECK(IsBitcoinKeyring(keyring_id_));
}

BitcoinBaseKeyring::~BitcoinBaseKeyring() = default;

bool BitcoinBaseKeyring::IsTestnet() const {
  return IsBitcoinTestnetKeyring(keyring_id_);
}

}  // namespace crux_wallet
