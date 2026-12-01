/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/token_preimage.h"

#include <sstream>

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/challenge_bypass_ristretto_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsTokenPreimageTest : public test::TestBase {};

TEST_F(CruxAdsTokenPreimageTest, FailToInitialize) {
  // Arrange
  const cbr::TokenPreimage token_preimage;

  // Act & Assert
  EXPECT_FALSE(token_preimage.has_value());
}

TEST_F(CruxAdsTokenPreimageTest, FailToInitializeWithEmptyBase64) {
  // Arrange
  const cbr::TokenPreimage token_preimage("");

  // Act & Assert
  EXPECT_FALSE(token_preimage.has_value());
}

TEST_F(CruxAdsTokenPreimageTest, FailToInitializeWithInvalidBase64) {
  // Arrange
  const cbr::TokenPreimage token_preimage(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_FALSE(token_preimage.has_value());
}

TEST_F(CruxAdsTokenPreimageTest, DecodeBase64) {
  // Act
  const cbr::TokenPreimage token_preimage =
      cbr::TokenPreimage::DecodeBase64(cbr::test::kTokenPreimageBase64);

  // Assert
  EXPECT_TRUE(token_preimage.has_value());
}

TEST_F(CruxAdsTokenPreimageTest, FailToDecodeEmptyBase64) {
  // Act
  const cbr::TokenPreimage token_preimage =
      cbr::TokenPreimage::DecodeBase64("");

  // Assert
  EXPECT_FALSE(token_preimage.has_value());
}

TEST_F(CruxAdsTokenPreimageTest, FailToDecodeInvalidBase64) {
  // Act
  const cbr::TokenPreimage token_preimage =
      cbr::TokenPreimage::DecodeBase64(cbr::test::kInvalidBase64);

  // Assert
  EXPECT_FALSE(token_preimage.has_value());
}

TEST_F(CruxAdsTokenPreimageTest, EncodeBase64) {
  // Arrange
  const cbr::TokenPreimage token_preimage(cbr::test::kTokenPreimageBase64);

  // Act & Assert
  EXPECT_EQ(cbr::test::kTokenPreimageBase64, token_preimage.EncodeBase64());
}

TEST_F(CruxAdsTokenPreimageTest, FailToEncodeBase64WhenUninitialized) {
  // Arrange
  const cbr::TokenPreimage token_preimage;

  // Act & Assert
  EXPECT_FALSE(token_preimage.EncodeBase64());
}

TEST_F(CruxAdsTokenPreimageTest, IsEqual) {
  // Arrange
  const cbr::TokenPreimage token_preimage(cbr::test::kTokenPreimageBase64);

  // Act & Assert
  EXPECT_EQ(token_preimage, token_preimage);
}

TEST_F(CruxAdsTokenPreimageTest, IsEqualWhenUninitialized) {
  // Arrange
  const cbr::TokenPreimage token_preimage;

  // Act & Assert
  EXPECT_EQ(token_preimage, token_preimage);
}

TEST_F(CruxAdsTokenPreimageTest, IsEmptyBase64Equal) {
  // Arrange
  const cbr::TokenPreimage token_preimage("");

  // Act & Assert
  EXPECT_EQ(token_preimage, token_preimage);
}

TEST_F(CruxAdsTokenPreimageTest, IsInvalidBase64Equal) {
  // Arrange
  const cbr::TokenPreimage token_preimage(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_EQ(token_preimage, token_preimage);
}

TEST_F(CruxAdsTokenPreimageTest, IsNotEqual) {
  // Arrange
  const cbr::TokenPreimage token_preimage(cbr::test::kTokenPreimageBase64);

  // Act & Assert
  const cbr::TokenPreimage another_token_preimage(cbr::test::kInvalidBase64);
  EXPECT_NE(another_token_preimage, token_preimage);
}

TEST_F(CruxAdsTokenPreimageTest, OutputStream) {
  // Arrange
  const cbr::TokenPreimage token_preimage(cbr::test::kTokenPreimageBase64);

  // Act
  std::stringstream ss;
  ss << token_preimage;

  // Assert
  EXPECT_EQ(cbr::test::kTokenPreimageBase64, ss.str());
}

TEST_F(CruxAdsTokenPreimageTest, OutputStreamWhenUninitialized) {
  // Arrange
  const cbr::TokenPreimage token_preimage;

  // Act
  std::stringstream ss;
  ss << token_preimage;

  // Assert
  EXPECT_THAT(ss.str(), ::testing::IsEmpty());
}

}  // namespace crux_ads
