// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_RUST_ORCHARD_EXTENDED_SPENDING_KEY_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_RUST_ORCHARD_EXTENDED_SPENDING_KEY_H_

#include <memory>
#include <optional>

#include "base/containers/span.h"
#include "crux/components/crux_wallet/common/zcash_utils.h"

namespace crux_wallet::orchard {

// Implements Orchard key generation from
// https://zips.z.cash/zip-0032#orchard-child-key-derivation
class OrchardExtendedSpendingKey {
 public:
  virtual ~OrchardExtendedSpendingKey() = default;

  // Generates master key using provided seed
  static std::unique_ptr<OrchardExtendedSpendingKey> GenerateFromSeed(
      base::span<const uint8_t> seed);

  // Derives hardened key using index and the current key
  virtual std::unique_ptr<OrchardExtendedSpendingKey> DeriveHardenedChild(
      uint32_t index) = 0;

  // Returns public or internal address that may be used as a recipient address
  // in transactions
  virtual std::optional<OrchardAddrRawPart> GetDiversifiedAddress(
      uint32_t div_index,
      OrchardAddressKind kind) = 0;

  virtual OrchardSpendingKey GetSpendingKey() = 0;

  virtual OrchardFullViewKey GetFullViewKey() = 0;
};

}  // namespace crux_wallet::orchard

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_RUST_ORCHARD_EXTENDED_SPENDING_KEY_H_
