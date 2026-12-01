/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_INTERNAL_HD_KEY_COMMON_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_INTERNAL_HD_KEY_COMMON_H_

#include <stddef.h>
#include <stdint.h>

#include <optional>

namespace crux_wallet {

inline constexpr size_t kEd25519SignatureSize = 64;
inline constexpr size_t kEd25519PublicKeySize = 32;
inline constexpr uint32_t kHardenedOffset = 0x80000000;

class DerivationIndex {
 public:
  static DerivationIndex Normal(uint32_t index);
  static DerivationIndex Hardened(uint32_t index);
  static DerivationIndex FromRawValueForTesting(uint32_t index);

  bool IsValid() const;

  bool is_hardened() const { return is_hardened_; }

  std::optional<uint32_t> GetValue() const;

 private:
  DerivationIndex(uint32_t index, bool is_hardened);

  uint32_t index_ = 0;
  bool is_hardened_ = false;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_INTERNAL_HD_KEY_COMMON_H_
