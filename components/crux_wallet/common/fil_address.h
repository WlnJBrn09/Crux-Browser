/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_COMMON_FIL_ADDRESS_H_
#define CRUX_COMPONENTS_CRUX_WALLET_COMMON_FIL_ADDRESS_H_

#include <stdint.h>

#include <optional>
#include <string>
#include <vector>

#include "base/containers/span.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"

namespace crux_wallet {

class EthAddress;

class FilAddress {
 public:
  static std::optional<mojom::FilecoinAddressProtocol> GetProtocolFromAddress(
      const std::string& address);

  static FilAddress FromUncompressedPublicKey(
      base::span<const uint8_t> public_key,
      mojom::FilecoinAddressProtocol protocol,
      const std::string& network);

  static FilAddress FromPayload(base::span<const uint8_t> payload,
                                mojom::FilecoinAddressProtocol protocol,
                                const std::string& network);
  static FilAddress FromAddress(const std::string& address);
  static FilAddress FromBytes(const std::string& chain_id,
                              base::span<const uint8_t> bytes);
  static FilAddress FromFEVMAddress(bool is_mainnet,
                                    const EthAddress& fevm_address);

  static bool IsValidAddress(const std::string& input);
  FilAddress();
  FilAddress(const FilAddress& other);
  ~FilAddress();
  bool operator==(const FilAddress& other) const;

  bool IsEmpty() const { return bytes_.empty(); }
  mojom::FilecoinAddressProtocol protocol() const { return protocol_; }
  std::string EncodeAsString() const;
  std::string network() const { return network_; }
  // Represents byte form of the Filecoin address
  // https://spec.filecoin.io/appendix/address/#section-appendix.address.bytes
  std::vector<uint8_t> GetBytes() const;
  std::vector<uint8_t> GetBytesForCbor() const;
  bool IsMainNet() const;

 private:
  bool IsEqual(const FilAddress& other) const;
  explicit FilAddress(base::span<const uint8_t> bytes,
                      mojom::FilecoinAddressProtocol protocol,
                      const std::string& network);

  mojom::FilecoinAddressProtocol protocol_ =
      mojom::FilecoinAddressProtocol::SECP256K1;
  std::string network_ = mojom::kFilecoinTestnet;
  std::vector<uint8_t> bytes_;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_COMMON_FIL_ADDRESS_H_
