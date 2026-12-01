/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/blinded_token.h"

#include <sstream>

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/challenge_bypass_ristretto_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsBlindedTokenTest : public test::TestBase {};

TEST_F(CruxAdsBlindedTokenTest, FailToInitialize) {
  // Arrange
  const cbr::BlindedToken blinded_token;

  // Act & Assert
  EXPECT_FALSE(blinded_token.has_value());
}

TEST_F(CruxAdsBlindedTokenTest, FailToInitializeWithEmptyBase64) {
  // Arrange
  const cbr::BlindedToken blinded_token("");

  // Act & Assert
  EXPECT_FALSE(blinded_token.has_value());
}

TEST_F(CruxAdsBlindedTokenTest, FailToInitializeWithInvalidBase64) {
  // Arrange
  const cbr::BlindedToken blinded_token(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_FALSE(blinded_token.has_value());
}

TEST_F(CruxAdsBlindedTokenTest, DecodeBase64) {
  // Act
  const cbr::BlindedToken blinded_token =
      cbr::BlindedToken::DecodeBase64(cbr::test::kBlindedTokenBase64);

  // Assert
  EXPECT_TRUE(blinded_token.has_value());
}

TEST_F(CruxAdsBlindedTokenTest, FailToDecodeEmptyBase64) {
  // Act
  const cbr::BlindedToken blinded_token = cbr::BlindedToken::DecodeBase64("");

  // Assert
  EXPECT_FALSE(blinded_token.has_value());
}

TEST_F(CruxAdsBlindedTokenTest, FailToDecodeInvalidBase64) {
  // Act
  const cbr::BlindedToken blinded_token =
      cbr::BlindedToken::DecodeBase64(cbr::test::kInvalidBase64);

  // Assert
  EXPECT_FALSE(blinded_token.has_value());
}

TEST_F(CruxAdsBlindedTokenTest, EncodeBase64) {
  // Arrange
  const cbr::BlindedToken blinded_token(cbr::test::kBlindedTokenBase64);

  // Act & Assert
  EXPECT_EQ(cbr::test::kBlindedTokenBase64, blinded_token.EncodeBase64());
}

TEST_F(CruxAdsBlindedTokenTest, FailToEncodeBase64WhenUninitialized) {
  // Arrange
  const cbr::BlindedToken blinded_token;

  // Act & Assert
  EXPECT_FALSE(blinded_token.EncodeBase64());
}

TEST_F(CruxAdsBlindedTokenTest, IsEqual) {
  // Arrange
  const cbr::BlindedToken blinded_token(cbr::test::kBlindedTokenBase64);

  // Act & Assert
  EXPECT_EQ(blinded_token, blinded_token);
}

TEST_F(CruxAdsBlindedTokenTest, IsEqualWhenUninitialized) {
  // Arrange
  const cbr::BlindedToken blinded_token;

  // Act & Assert
  EXPECT_EQ(blinded_token, blinded_token);
}

TEST_F(CruxAdsBlindedTokenTest, IsEmptyBase64Equal) {
  // Arrange
  const cbr::BlindedToken blinded_token("");

  // Act & Assert
  EXPECT_EQ(blinded_token, blinded_token);
}

TEST_F(CruxAdsBlindedTokenTest, IsInvalidBase64Equal) {
  // Arrange
  const cbr::BlindedToken blinded_token(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_EQ(blinded_token, blinded_token);
}

TEST_F(CruxAdsBlindedTokenTest, IsNotEqual) {
  // Act & Assert
  EXPECT_NE(cbr::BlindedToken(cbr::test::kBlindedTokenBase64),
            cbr::BlindedToken(cbr::test::kInvalidBase64));
}

TEST_F(CruxAdsBlindedTokenTest, OutputStream) {
  // Arrange
  const cbr::BlindedToken blinded_token(cbr::test::kBlindedTokenBase64);

  // Act
  std::stringstream ss;
  ss << blinded_token;

  // Assert
  EXPECT_EQ(cbr::test::kBlindedTokenBase64, ss.str());
}

TEST_F(CruxAdsBlindedTokenTest, OutputStreamWhenUninitialized) {
  // Arrange
  const cbr::BlindedToken blinded_token;

  // Act
  std::stringstream ss;
  ss << blinded_token;

  // Assert
  EXPECT_THAT(ss.str(), ::testing::IsEmpty());
}

}  // namespace crux_ads
