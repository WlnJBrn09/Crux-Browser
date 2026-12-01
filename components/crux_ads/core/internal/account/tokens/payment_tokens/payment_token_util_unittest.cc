/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/payment_token_util.h"

#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/payment_token_info.h"
#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/payment_tokens.h"
#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/test/payment_tokens_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsPaymentTokenUtilTest : public test::TestBase {};

TEST_F(CruxAdsPaymentTokenUtilTest, AddPaymentTokens) {
  // Arrange
  const PaymentTokenList payment_tokens = test::BuildPaymentTokens(/*count=*/2);
  ASSERT_THAT(payment_tokens, ::testing::SizeIs(2));

  const PaymentTokenInfo& token_1 = payment_tokens.at(0);
  const PaymentTokenInfo& token_2 = payment_tokens.at(1);

  test::GetPaymentTokens().SetTokens({token_1});

  // Act
  AddPaymentTokens({token_2});

  // Assert
  const PaymentTokenList expected_payment_tokens = {token_1, token_2};
  EXPECT_EQ(expected_payment_tokens, GetAllPaymentTokens());
}

TEST_F(CruxAdsPaymentTokenUtilTest, PaymentTokenCount) {
  // Arrange
  test::SetPaymentTokens(/*count=*/3);

  // Act & Assert
  EXPECT_EQ(3U, PaymentTokenCount());
}

}  // namespace crux_ads
