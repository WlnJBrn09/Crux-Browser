/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/signed_token.h"

#include <sstream>

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/challenge_bypass_ristretto_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsSignedTokenTest : public test::TestBase {};

TEST_F(CruxAdsSignedTokenTest, FailToInitialize) {
  // Arrange
  const cbr::SignedToken signed_token;

  // Act & Assert
  EXPECT_FALSE(signed_token.has_value());
}

TEST_F(CruxAdsSignedTokenTest, FailToInitializeWithEmptyBase64) {
  // Arrange
  const cbr::SignedToken signed_token("");

  // Act & Assert
  EXPECT_FALSE(signed_token.has_value());
}

TEST_F(CruxAdsSignedTokenTest, FailToInitializeWithInvalidBase64) {
  // Arrange
  const cbr::SignedToken signed_token(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_FALSE(signed_token.has_value());
}

TEST_F(CruxAdsSignedTokenTest, DecodeBase64) {
  // Act
  const cbr::SignedToken signed_token =
      cbr::SignedToken::DecodeBase64(cbr::test::kSignedTokenBase64);

  // Assert
  EXPECT_TRUE(signed_token.has_value());
}

TEST_F(CruxAdsSignedTokenTest, FailToDecodeEmptyBase64) {
  // Act
  const cbr::SignedToken signed_token = cbr::SignedToken::DecodeBase64("");

  // Assert
  EXPECT_FALSE(signed_token.has_value());
}

TEST_F(CruxAdsSignedTokenTest, FailToDecodeInvalidBase64) {
  // Act
  const cbr::SignedToken signed_token =
      cbr::SignedToken::DecodeBase64(cbr::test::kInvalidBase64);

  // Assert
  EXPECT_FALSE(signed_token.has_value());
}

TEST_F(CruxAdsSignedTokenTest, EncodeBase64) {
  // Arrange
  const cbr::SignedToken signed_token(cbr::test::kSignedTokenBase64);

  // Act & Assert
  EXPECT_EQ(cbr::test::kSignedTokenBase64, signed_token.EncodeBase64());
}

TEST_F(CruxAdsSignedTokenTest, FailToEncodeBase64WhenUninitialized) {
  // Arrange
  const cbr::SignedToken signed_token;

  // Act & Assert
  EXPECT_FALSE(signed_token.EncodeBase64());
}

TEST_F(CruxAdsSignedTokenTest, IsEqual) {
  // Arrange
  const cbr::SignedToken signed_token(cbr::test::kSignedTokenBase64);

  // Act & Assert
  EXPECT_EQ(signed_token, signed_token);
}

TEST_F(CruxAdsSignedTokenTest, IsEqualWhenUninitialized) {
  // Arrange
  const cbr::SignedToken signed_token;

  // Act & Assert
  EXPECT_EQ(signed_token, signed_token);
}

TEST_F(CruxAdsSignedTokenTest, IsEmptyBase64Equal) {
  // Arrange
  const cbr::SignedToken signed_token("");

  // Act & Assert
  EXPECT_EQ(signed_token, signed_token);
}

TEST_F(CruxAdsSignedTokenTest, IsInvalidBase64Equal) {
  // Arrange
  const cbr::SignedToken signed_token(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_EQ(signed_token, signed_token);
}

TEST_F(CruxAdsSignedTokenTest, IsNotEqual) {
  // Arrange
  const cbr::SignedToken signed_token(cbr::test::kSignedTokenBase64);

  // Act & Assert
  const cbr::SignedToken another_signed_token(cbr::test::kInvalidBase64);
  EXPECT_NE(another_signed_token, signed_token);
}

TEST_F(CruxAdsSignedTokenTest, OutputStream) {
  // Arrange
  const cbr::SignedToken signed_token(cbr::test::kSignedTokenBase64);

  // Act
  std::stringstream ss;
  ss << signed_token;

  // Assert
  EXPECT_EQ(cbr::test::kSignedTokenBase64, ss.str());
}

TEST_F(CruxAdsSignedTokenTest, OutputStreamWhenUninitialized) {
  // Arrange
  const cbr::SignedToken signed_token;

  // Act
  std::stringstream ss;
  ss << signed_token;

  // Assert
  EXPECT_THAT(ss.str(), ::testing::IsEmpty());
}

}  // namespace crux_ads
