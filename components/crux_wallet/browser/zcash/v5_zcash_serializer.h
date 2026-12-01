/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_V5_ZCASH_SERIALIZER_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_V5_ZCASH_SERIALIZER_H_

#include <array>
#include <optional>
#include <vector>

#include "base/gtest_prod_util.h"
#include "crux/components/crux_wallet/browser/keyring_service.h"
#include "crux/components/crux_wallet/browser/zcash/zcash_transaction.h"
#include "crux/components/crux_wallet/common/btc_like_serializer_stream.h"
#include "crux/components/crux_wallet/common/hash_utils.h"

namespace crux_wallet {

// ZCash v5 transaction serialization (ZIP-225 / ZIP-244).
class ZCashV5Serializer {
 public:
  static std::array<uint8_t, kZCashDigestSize> CalculateTxIdDigest(
      const ZCashTransaction& tx);
  static std::array<uint8_t, kZCashDigestSize> CalculateSignatureDigest(
      const ZCashTransaction& tx,
      const std::optional<ZCashTransaction::TxInput>& input);
  static std::vector<uint8_t> SerializeRawTransaction(
      const ZCashTransaction& tx);
  static bool SignTransparentPartV5(KeyringService& keyring_service,
                                    const mojom::AccountIdPtr& account_id,
                                    ZCashTransaction& tx);

 private:
  FRIEND_TEST_ALL_PREFIXES(ZCashV5SerializerTest, HashHeader);
  FRIEND_TEST_ALL_PREFIXES(ZCashV5SerializerTest, OrchardBundle);

  static void PushHeader(const ZCashTransaction& tx,
                         BtcLikeSerializerStream& stream);
  static std::array<uint8_t, kZCashDigestSize> HashHeader(
      const ZCashTransaction& tx);
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_V5_ZCASH_SERIALIZER_H_
