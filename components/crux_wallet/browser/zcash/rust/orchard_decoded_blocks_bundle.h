// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_RUST_ORCHARD_DECODED_BLOCKS_BUNDLE_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_RUST_ORCHARD_DECODED_BLOCKS_BUNDLE_H_

#include <memory>
#include <vector>

#include "crux/components/crux_wallet/browser/internal/orchard_storage/orchard_shard_tree_types.h"

namespace crux_wallet::orchard {

// Contains result of the batch block decoding.
// This includes Orchard leafs to be inserterted to the shard tree and
// a set of dicovered Orchard spendable notes.
class OrchardDecodedBlocksBundle {
 public:
  virtual ~OrchardDecodedBlocksBundle() = default;
  virtual std::optional<std::vector<::crux_wallet::OrchardNote>>
  GetDiscoveredNotes() = 0;
};

}  // namespace crux_wallet::orchard

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_RUST_ORCHARD_DECODED_BLOCKS_BUNDLE_H_
