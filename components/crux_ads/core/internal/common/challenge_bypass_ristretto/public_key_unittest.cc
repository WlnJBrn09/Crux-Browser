/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/public_key.h"

#include <sstream>

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/challenge_bypass_ristretto_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsPublicKeyTest : public test::TestBase {};

TEST_F(CruxAdsPublicKeyTest, FailToInitialize) {
  // Arrange
  const cbr::PublicKey public_key;

  // Act & Assert
  EXPECT_FALSE(public_key.has_value());
}

TEST_F(CruxAdsPublicKeyTest, FailToInitializeWithEmptyBase64) {
  // Arrange
  const cbr::PublicKey public_key("");

  // Act & Assert
  EXPECT_FALSE(public_key.has_value());
}

TEST_F(CruxAdsPublicKeyTest, FailToInitializeWithInvalidBase64) {
  // Arrange
  const cbr::PublicKey public_key(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_FALSE(public_key.has_value());
}

TEST_F(CruxAdsPublicKeyTest, DecodeBase64) {
  // Act
  const cbr::PublicKey public_key =
      cbr::PublicKey::DecodeBase64(cbr::test::kPublicKeyBase64);

  // Assert
  EXPECT_TRUE(public_key.has_value());
}

TEST_F(CruxAdsPublicKeyTest, FailToDecodeEmptyBase64) {
  // Act
  const cbr::PublicKey public_key = cbr::PublicKey::DecodeBase64("");

  // Assert
  EXPECT_FALSE(public_key.has_value());
}

TEST_F(CruxAdsPublicKeyTest, FailToDecodeInvalidBase64) {
  // Act
  const cbr::PublicKey public_key =
      cbr::PublicKey::DecodeBase64(cbr::test::kInvalidBase64);

  // Assert
  EXPECT_FALSE(public_key.has_value());
}

TEST_F(CruxAdsPublicKeyTest, EncodeBase64) {
  // Arrange
  const cbr::PublicKey public_key(cbr::test::kPublicKeyBase64);

  // Act & Assert
  EXPECT_EQ(cbr::test::kPublicKeyBase64, public_key.EncodeBase64());
}

TEST_F(CruxAdsPublicKeyTest, FailToEncodeBase64WhenUninitialized) {
  // Arrange
  const cbr::PublicKey public_key;

  // Act & Assert
  EXPECT_FALSE(public_key.EncodeBase64());
}

TEST_F(CruxAdsPublicKeyTest, IsEqual) {
  // Arrange
  const cbr::PublicKey public_key(cbr::test::kPublicKeyBase64);

  // Act & Assert
  EXPECT_EQ(public_key, public_key);
}

TEST_F(CruxAdsPublicKeyTest, IsEqualWhenUninitialized) {
  // Arrange
  const cbr::PublicKey public_key;

  // Act & Assert
  EXPECT_EQ(public_key, public_key);
}

TEST_F(CruxAdsPublicKeyTest, IsEmptyBase64Equal) {
  // Arrange
  const cbr::PublicKey public_key("");

  // Act & Assert
  EXPECT_EQ(public_key, public_key);
}

TEST_F(CruxAdsPublicKeyTest, IsInvalidBase64Equal) {
  // Arrange
  const cbr::PublicKey public_key(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_EQ(public_key, public_key);
}

TEST_F(CruxAdsPublicKeyTest, IsNotEqual) {
  // Arrange
  const cbr::PublicKey public_key(cbr::test::kPublicKeyBase64);

  // Act & Assert
  const cbr::PublicKey another_public_key(cbr::test::kInvalidBase64);
  EXPECT_NE(another_public_key, public_key);
}

TEST_F(CruxAdsPublicKeyTest, OutputStream) {
  // Arrange
  const cbr::PublicKey public_key(cbr::test::kPublicKeyBase64);

  // Act
  std::stringstream ss;
  ss << public_key;

  // Assert
  EXPECT_EQ(cbr::test::kPublicKeyBase64, ss.str());
}

TEST_F(CruxAdsPublicKeyTest, OutputStreamWhenUninitialized) {
  // Arrange
  const cbr::PublicKey public_key;

  // Act
  std::stringstream ss;
  ss << public_key;

  // Assert
  EXPECT_THAT(ss.str(), ::testing::IsEmpty());
}

}  // namespace crux_ads
