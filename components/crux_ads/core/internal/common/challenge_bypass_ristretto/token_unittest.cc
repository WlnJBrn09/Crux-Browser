/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/token.h"

#include <sstream>

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/challenge_bypass_ristretto_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsTokenTest : public test::TestBase {};

TEST_F(CruxAdsTokenTest, Random) {
  // Arrange
  const cbr::Token token;

  // Act & Assert
  EXPECT_TRUE(token.has_value());
}

TEST_F(CruxAdsTokenTest, FailToInitializeWithEmptyBase64) {
  // Arrange
  const cbr::Token token("");

  // Act & Assert
  EXPECT_FALSE(token.has_value());
}

TEST_F(CruxAdsTokenTest, FailToInitializeWithInvalidBase64) {
  // Arrange
  const cbr::Token token(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_FALSE(token.has_value());
}

TEST_F(CruxAdsTokenTest, DecodeBase64) {
  // Act
  const cbr::Token token = cbr::Token::DecodeBase64(cbr::test::kTokenBase64);

  // Assert
  EXPECT_TRUE(token.has_value());
}

TEST_F(CruxAdsTokenTest, FailToDecodeEmptyBase64) {
  // Act
  const cbr::Token token = cbr::Token::DecodeBase64("");

  // Assert
  EXPECT_FALSE(token.has_value());
}

TEST_F(CruxAdsTokenTest, FailToDecodeInvalidBase64) {
  // Act
  const cbr::Token token = cbr::Token::DecodeBase64(cbr::test::kInvalidBase64);

  // Assert
  EXPECT_FALSE(token.has_value());
}

TEST_F(CruxAdsTokenTest, EncodeBase64) {
  // Arrange
  const cbr::Token token(cbr::test::kTokenBase64);

  // Act & Assert
  EXPECT_EQ(cbr::test::kTokenBase64, token.EncodeBase64());
}

TEST_F(CruxAdsTokenTest, EncodeRandomBase64) {
  // Arrange
  const cbr::Token token;

  // Act & Assert
  EXPECT_TRUE(token.EncodeBase64());
}

TEST_F(CruxAdsTokenTest, IsEqual) {
  // Arrange
  const cbr::Token token;

  // Act & Assert
  EXPECT_EQ(token, token);
}

TEST_F(CruxAdsTokenTest, IsEmptyBase64Equal) {
  // Arrange
  const cbr::Token token("");

  // Act & Assert
  EXPECT_EQ(token, token);
}

TEST_F(CruxAdsTokenTest, IsInvalidBase64Equal) {
  // Arrange
  const cbr::Token token(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_EQ(token, token);
}

TEST_F(CruxAdsTokenTest, IsNotEqual) {
  // Arrange
  const cbr::Token token;

  // Act & Assert
  const cbr::Token another_token;
  EXPECT_NE(another_token, token);
}

TEST_F(CruxAdsTokenTest, OutputStream) {
  // Arrange
  const cbr::Token token(cbr::test::kTokenBase64);

  // Act
  std::stringstream ss;
  ss << token;

  // Assert
  EXPECT_EQ(cbr::test::kTokenBase64, ss.str());
}

}  // namespace crux_ads
