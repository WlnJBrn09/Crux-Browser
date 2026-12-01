/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_HD_KEYRING_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_HD_KEYRING_H_

#include <array>
#include <memory>
#include <optional>
#include <string>

#include "base/containers/span.h"
#include "crux/components/crux_wallet/browser/internal/hd_key_ed25519_slip23.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"

namespace crux_wallet {

struct CardanoSignMessageResult {
  std::array<uint8_t, kEd25519PublicKeySize> pubkey = {};
  std::array<uint8_t, kEd25519SignatureSize> signature = {};
};

// Keyring based on SLIP-0023 keys.
class CardanoHDKeyring {
 public:
  CardanoHDKeyring(base::span<const uint8_t> entropy,
                   mojom::KeyringId keyring_id);
  ~CardanoHDKeyring();
  CardanoHDKeyring(const CardanoHDKeyring&) = delete;
  CardanoHDKeyring& operator=(const CardanoHDKeyring&) = delete;

  mojom::CardanoAddressPtr GetAddress(
      uint32_t account,
      const mojom::CardanoKeyId& payment_key_id);

  std::optional<std::string> AddNewHDAccount(uint32_t index);

  std::optional<CardanoSignMessageResult> SignMessage(
      uint32_t account,
      const mojom::CardanoKeyId& key_id,
      base::span<const uint8_t> message);

  mojom::KeyringId keyring_id() const { return keyring_id_; }
  bool IsTestnet() const;

 private:
  std::unique_ptr<HDKeyEd25519Slip23> DeriveAccount(uint32_t index) const;
  std::unique_ptr<HDKeyEd25519Slip23> DeriveKey(
      uint32_t account,
      const mojom::CardanoKeyId& key_id);

  std::unique_ptr<HDKeyEd25519Slip23> accounts_root_;

  mojom::KeyringId keyring_id_;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_HD_KEYRING_H_
