/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_CIP30_SERIALIZER_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_CIP30_SERIALIZER_H_

#include <optional>
#include <vector>

#include "base/containers/span.h"
#include "crux/components/crux_wallet/common/cardano_address.h"

namespace crux_wallet {

// Utility class for serializing data for CIP-30/CIP-8 signing.
// https://github.com/cardano-foundation/CIPs/tree/master/CIP-0030#apisigndataaddr-address-payload-bytes-promisedatasignature
class CardanoCip30Serializer {
 public:
  CardanoCip30Serializer();
  ~CardanoCip30Serializer();

  // Returns CBOR-serialized payload for further Ed25519 signing.
  static std::vector<uint8_t> SerializedSignPayload(
      const CardanoAddress& payment_address,
      base::span<const uint8_t> message);

  // Returns CBOR-serialized COSE_Key to be a part of `DataSignature` as a
  // `key` field.
  static std::vector<uint8_t> SerializeSignedDataKey(
      const CardanoAddress& payment_address,
      base::span<const uint8_t> pubkey);

  // Returns CBOR-serialized COSE_Sign1 to be a part of `DataSignature` as a
  // `signature ` field.
  static std::vector<uint8_t> SerializeSignedDataSignature(
      const CardanoAddress& payment_address,
      base::span<const uint8_t> message,
      base::span<const uint8_t> signature);
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_CIP30_SERIALIZER_H_
