/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_SERIALIZER_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_SERIALIZER_H_

#include <array>
#include <vector>

#include "crux/components/crux_wallet/browser/keyring_service.h"
#include "crux/components/crux_wallet/browser/zcash/zcash_transaction.h"
#include "crux/components/crux_wallet/common/hash_utils.h"

namespace crux_wallet {

// Entry points for ZCash v5 transaction serialization.
// Version-specific work is handled by ZCashV5Serializer (ZIP-244); shared
// primitives live in ZCashSerializerUtils.
class ZCashSerializer {
 public:
  static std::array<uint8_t, kZCashDigestSize> CalculateTxIdDigest(
      const ZCashTransaction& zcash_transaction);
  static std::vector<uint8_t> SerializeRawTransaction(
      const ZCashTransaction& zcash_transaction);
  static bool SignTransparentPart(KeyringService& keyring_service,
                                  const mojom::AccountIdPtr& account_id,
                                  ZCashTransaction& tx);

  static void SerializeSignature(const ZCashTransaction& tx,
                                 ZCashTransaction::TxInput& input,
                                 const std::vector<uint8_t>& pubkey,
                                 const std::vector<uint8_t>& signature);
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_SERIALIZER_H_
