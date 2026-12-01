/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/confirmation_tokens.h"

#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/confirmation_token_info.h"
#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/test/confirmation_tokens_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConfirmationTokensTest : public test::TestBase {};

TEST_F(CruxAdsConfirmationTokensTest, GetToken) {
  // Arrange
  const ConfirmationTokenList tokens =
      test::BuildConfirmationTokens(/*count=*/2);
  ASSERT_THAT(tokens, ::testing::SizeIs(2));

  ConfirmationTokens confirmation_tokens;
  confirmation_tokens.Set(tokens);

  // Act & Assert
  EXPECT_EQ(tokens.front(), confirmation_tokens.Get());
}

TEST_F(CruxAdsConfirmationTokensTest, GetAllTokens) {
  // Arrange
  const ConfirmationTokenList tokens =
      test::BuildConfirmationTokens(/*count=*/2);
  ASSERT_THAT(tokens, ::testing::SizeIs(2));

  ConfirmationTokens confirmation_tokens;
  confirmation_tokens.Set(tokens);

  // Act & Assert
  EXPECT_EQ(tokens, confirmation_tokens.GetAll());
}

TEST_F(CruxAdsConfirmationTokensTest, SetTokens) {
  // Arrange
  const ConfirmationTokenList tokens =
      test::BuildConfirmationTokens(/*count=*/2);
  ASSERT_THAT(tokens, ::testing::SizeIs(2));

  ConfirmationTokens confirmation_tokens;

  // Act
  confirmation_tokens.Set(tokens);

  // Assert
  EXPECT_EQ(tokens, confirmation_tokens.GetAll());
}

TEST_F(CruxAdsConfirmationTokensTest, SetEmptyTokens) {
  // Arrange
  ConfirmationTokens confirmation_tokens;

  // Act
  confirmation_tokens.Set({});

  // Assert
  EXPECT_TRUE(confirmation_tokens.IsEmpty());
}

TEST_F(CruxAdsConfirmationTokensTest, AddTokens) {
  // Arrange
  const ConfirmationTokenList tokens =
      test::BuildConfirmationTokens(/*count=*/2);
  ASSERT_THAT(tokens, ::testing::SizeIs(2));

  ConfirmationTokens confirmation_tokens;
  confirmation_tokens.Set({tokens.at(0)});

  // Act
  confirmation_tokens.Add({tokens.at(1)});

  // Assert
  EXPECT_EQ(2U, confirmation_tokens.Count());
}

TEST_F(CruxAdsConfirmationTokensTest, AddEmptyTokens) {
  // Arrange
  ConfirmationTokens confirmation_tokens;

  // Act
  confirmation_tokens.Add({});

  // Assert
  EXPECT_TRUE(confirmation_tokens.IsEmpty());
}

TEST_F(CruxAdsConfirmationTokensTest, DoNotAddDuplicateTokens) {
  // Arrange
  const ConfirmationTokenInfo confirmation_token =
      test::BuildConfirmationToken();

  ConfirmationTokens confirmation_tokens;
  confirmation_tokens.Add({confirmation_token});

  // Act
  confirmation_tokens.Add({confirmation_token});

  // Assert
  EXPECT_EQ(1U, confirmation_tokens.Count());
}

TEST_F(CruxAdsConfirmationTokensTest, RemoveToken) {
  // Arrange
  const ConfirmationTokenList tokens =
      test::BuildConfirmationTokens(/*count=*/2);
  ASSERT_THAT(tokens, ::testing::SizeIs(2));

  ConfirmationTokens confirmation_tokens;
  confirmation_tokens.Set(tokens);

  const ConfirmationTokenInfo& token_1 = tokens.at(0);
  const ConfirmationTokenInfo& token_2 = tokens.at(1);

  // Act
  confirmation_tokens.Remove(token_2);

  // Assert
  EXPECT_EQ(ConfirmationTokenList{token_1}, confirmation_tokens.GetAll());
}

TEST_F(CruxAdsConfirmationTokensTest, TokenDoesExist) {
  // Arrange
  const ConfirmationTokenInfo confirmation_token =
      test::BuildConfirmationToken();

  ConfirmationTokens confirmation_tokens;
  confirmation_tokens.Set({confirmation_token});

  // Act & Assert
  EXPECT_TRUE(confirmation_tokens.Exists(confirmation_token));
}

TEST_F(CruxAdsConfirmationTokensTest, TokenDoesNotExist) {
  // Arrange
  ConfirmationTokens confirmation_tokens;

  // Act & Assert
  EXPECT_FALSE(confirmation_tokens.Exists(test::BuildConfirmationToken()));
}

TEST_F(CruxAdsConfirmationTokensTest, Count) {
  // Arrange
  ConfirmationTokens confirmation_tokens;
  confirmation_tokens.Set(test::BuildConfirmationTokens(/*count=*/3));

  // Act & Assert
  EXPECT_EQ(3U, confirmation_tokens.Count());
}

TEST_F(CruxAdsConfirmationTokensTest, IsEmpty) {
  // Arrange
  const ConfirmationTokens confirmation_tokens;

  // Act & Assert
  EXPECT_TRUE(confirmation_tokens.IsEmpty());
}

TEST_F(CruxAdsConfirmationTokensTest, IsNotEmpty) {
  // Arrange
  const ConfirmationTokenInfo confirmation_token =
      test::BuildConfirmationToken();

  ConfirmationTokens confirmation_tokens;
  confirmation_tokens.Set({confirmation_token});

  // Act & Assert
  EXPECT_FALSE(confirmation_tokens.IsEmpty());
}

}  // namespace crux_ads
