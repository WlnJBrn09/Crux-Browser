/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/token_util.h"

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/token_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/token.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsTokenUtilTest, TokensToRawTokens) {
  // Arrange
  const cbr::TokenList tokens = cbr::test::GetTokens();

  // Act
  const std::vector<challenge_bypass_ristretto::Token> raw_tokens =
      ToRawTokens(tokens);

  // Assert
  std::vector<challenge_bypass_ristretto::Token> expected_raw_tokens;
  expected_raw_tokens.reserve(tokens.size());
  for (const auto& token : tokens) {
    expected_raw_tokens.push_back(token.get());
  }
  EXPECT_EQ(expected_raw_tokens, raw_tokens);
}

TEST(CruxAdsTokenUtilTest, EmptyTokensToRawTokens) {
  // Act
  const std::vector<challenge_bypass_ristretto::Token> raw_tokens =
      cbr::ToRawTokens({});

  // Assert
  EXPECT_THAT(raw_tokens, ::testing::IsEmpty());
}

}  // namespace crux_ads
