/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/wallet/wallet_util.h"

#include "crux/components/crux_ads/core/internal/account/wallet/test/wallet_test_constants.h"
#include "crux/components/crux_ads/core/internal/account/wallet/wallet_info.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsWalletUtilTest, MaybeBuildWalletFromRecoverySeed) {
  // Act
  std::optional<WalletInfo> wallet = MaybeBuildWalletFromRecoverySeed(
      test::kWalletPaymentId, test::kWalletRecoverySeedBase64);
  ASSERT_TRUE(wallet);

  // Assert
  EXPECT_THAT(*wallet, ::testing::FieldsAre(test::kWalletPaymentId,
                                            test::kWalletPublicKey,
                                            test::kWalletSecretKey));
}

TEST(CruxAdsWalletUtilTest, DoesNotBuildWalletFromInvalidRecoverySeed) {
  // Act & Assert
  EXPECT_FALSE(MaybeBuildWalletFromRecoverySeed(
      test::kWalletPaymentId, test::kInvalidWalletRecoverySeed));
}

}  // namespace crux_ads
