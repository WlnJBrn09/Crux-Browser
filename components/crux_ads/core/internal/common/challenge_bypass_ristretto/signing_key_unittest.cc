/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/signing_key.h"

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/blinded_token.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/public_key.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/signed_token.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/blinded_token_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/challenge_bypass_ristretto_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/signed_token_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/token_preimage_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/token_preimage.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/unblinded_token.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsSigningKeyTest : public test::TestBase {};

TEST_F(CruxAdsSigningKeyTest, FailToInitializeWithEmptyBase64) {
  // Arrange
  const cbr::SigningKey signing_key("");

  // Act & Assert
  EXPECT_FALSE(signing_key.has_value());
}

TEST_F(CruxAdsSigningKeyTest, FailToInitializeWithInvalidBase64) {
  // Arrange
  const cbr::SigningKey signing_key(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_FALSE(signing_key.has_value());
}

TEST_F(CruxAdsSigningKeyTest, DecodeBase64) {
  // Act
  const cbr::SigningKey signing_key =
      cbr::SigningKey::DecodeBase64(cbr::test::kSigningKeyBase64);

  // Assert
  EXPECT_TRUE(signing_key.has_value());
}

TEST_F(CruxAdsSigningKeyTest, FailToDecodeEmptyBase64) {
  // Act
  const cbr::SigningKey signing_key = cbr::SigningKey::DecodeBase64("");

  // Assert
  EXPECT_FALSE(signing_key.has_value());
}

TEST_F(CruxAdsSigningKeyTest, FailToDecodeInvalidBase64) {
  // Act
  const cbr::SigningKey signing_key =
      cbr::SigningKey::DecodeBase64(cbr::test::kInvalidBase64);

  // Assert
  EXPECT_FALSE(signing_key.has_value());
}

TEST_F(CruxAdsSigningKeyTest, EncodeBase64) {
  // Arrange
  const cbr::SigningKey signing_key(cbr::test::kSigningKeyBase64);

  // Act & Assert
  EXPECT_EQ(cbr::test::kSigningKeyBase64, signing_key.EncodeBase64());
}

TEST_F(CruxAdsSigningKeyTest, Sign) {
  // Arrange
  const cbr::SigningKey signing_key(cbr::test::kSigningKeyBase64);

  // Act & Assert
  EXPECT_EQ(cbr::test::GetSignedToken(),
            signing_key.Sign(cbr::test::GetBlindedToken()));
}

TEST_F(CruxAdsSigningKeyTest, FailToSignWithInvalidBlindedToken) {
  // Arrange
  const cbr::SigningKey signing_key(cbr::test::kSigningKeyBase64);

  // Act & Assert
  EXPECT_FALSE(signing_key.Sign(cbr::test::GetInvalidBlindedToken()));
}

TEST_F(CruxAdsSigningKeyTest, RederiveUnblindedTokenDeprecated) {
  // Arrange
  cbr::SigningKey signing_key(cbr::test::kSigningKeyBase64);

  // Act & Assert
  // The deprecated derivation produces the legacy unblinded token, which
  // differs from the RFC 9497 `kUnblindedTokenBase64`.
  const cbr::UnblindedToken deprecated_unblinded_token(
      R"(IXDCnZnVEJ0orkbZfr2ut2NQPQ0ofdervKBmQ2hyjcClGCjA3/ExbBumO0ua5cxwo//nN0uKQ60kknru8hRXx0DWhwHwuFlxmot8WgVbnQ0XtPx7q9BG0jbI00AJStwN)");
  EXPECT_EQ(deprecated_unblinded_token,
            signing_key.RederiveUnblindedTokenDeprecated(
                cbr::test::GetTokenPreimage()));
}

TEST_F(CruxAdsSigningKeyTest,
       FailToRederiveUnblindedTokenDeprecatedWithInvalidTokenPreimage) {
  // Arrange
  cbr::SigningKey signing_key(cbr::test::kSigningKeyBase64);

  // Act & Assert
  EXPECT_FALSE(signing_key.RederiveUnblindedTokenDeprecated(
      cbr::test::GetInvalidTokenPreimage()));
}

TEST_F(CruxAdsSigningKeyTest, GetPublicKey) {
  // Arrange
  cbr::SigningKey signing_key(cbr::test::kSigningKeyBase64);

  // Act & Assert
  EXPECT_EQ(cbr::PublicKey(cbr::test::kPublicKeyBase64),
            signing_key.GetPublicKey());
}

TEST_F(CruxAdsSigningKeyTest, IsEqual) {
  // Arrange
  const cbr::SigningKey signing_key;

  // Act & Assert
  EXPECT_EQ(signing_key, signing_key);
}

TEST_F(CruxAdsSigningKeyTest, IsEmptyBase64Equal) {
  // Arrange
  const cbr::SigningKey signing_key("");

  // Act & Assert
  EXPECT_EQ(signing_key, signing_key);
}

TEST_F(CruxAdsSigningKeyTest, IsInvalidBase64Equal) {
  // Arrange
  const cbr::SigningKey signing_key(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_EQ(signing_key, signing_key);
}

TEST_F(CruxAdsSigningKeyTest, IsNotEqual) {
  // Arrange
  const cbr::SigningKey signing_key;

  // Act & Assert
  const cbr::SigningKey another_signing_key;
  EXPECT_NE(another_signing_key, signing_key);
}

TEST_F(CruxAdsSigningKeyTest, OutputStream) {
  // Arrange
  const cbr::SigningKey signing_key(cbr::test::kSigningKeyBase64);

  // Act
  std::stringstream ss;
  ss << signing_key;

  // Assert
  EXPECT_EQ(cbr::test::kSigningKeyBase64, ss.str());
}

}  // namespace crux_ads
