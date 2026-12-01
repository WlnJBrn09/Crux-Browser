// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_RUST_ORCHARD_TESTING_SHARD_TREE_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_RUST_ORCHARD_TESTING_SHARD_TREE_H_

#include <memory>

#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/zcash_utils.h"

namespace crux_wallet {

class OrchardStorage;

namespace orchard {

class OrchardShardTree;

// Creates a small tree height of 8 for testing purposes.
std::unique_ptr<OrchardShardTree> CreateShardTreeForTesting(  // IN-TEST
    ::crux_wallet::OrchardStorage& storage,
    const mojom::AccountIdPtr& account_id,
    OrchardPool pool);

}  // namespace orchard
}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_RUST_ORCHARD_TESTING_SHARD_TREE_H_
