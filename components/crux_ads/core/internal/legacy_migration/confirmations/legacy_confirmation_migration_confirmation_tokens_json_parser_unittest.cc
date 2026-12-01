/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/legacy_migration/confirmations/legacy_confirmation_migration_confirmation_tokens_json_parser.h"

#include "base/test/task_environment.h"
#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/confirmation_token_info.h"
#include "crux/components/crux_ads/core/internal/account/wallet/test/wallet_test_util.h"
#include "crux/components/crux_ads/core/internal/account/wallet/wallet_info.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/public_key.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/unblinded_token.h"
#include "crux/components/crux_ads/core/internal/common/test/test_constants.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads::json::reader {

class CruxAdsLegacyConfirmationMigrationConfirmationTokensJsonParserTest
    : public ::testing::Test {
 protected:
  base::test::TaskEnvironment task_environment_;
};

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationTokensJsonParserTest,
       ParseConfirmationTokens) {
  // Act
  std::optional<ConfirmationTokenList> confirmation_tokens =
      ParseConfirmationTokens(R"JSON({
    "unblinded_tokens": [
      {
        "unblinded_token": "IXDCnZnVEJ0orkbZfr2ut2NQPQ0ofdervKBmQ2hyjcClGCjA3/ExbBumO0ua5cxwo//nN0uKQ60kknru8hRXx0DWhwHwuFlxmot8WgVbnQ0XtPx7q9BG0jbI00AJStwN",
        "public_key": "QnShwT9vRebch3WDu28nqlTaNCU5MaOF1n4VV4Q3K1g=",
        "signature": "QDgYBeSL9ZWx8+/EHa3x3/LjVaQfiVu1ix7pnlTEgAzJw4Sc1e48Jyrj0/p/+NPqk8udleb4jZWlWDjy+m7fCA=="
      },
      {
        "unblinded_token": "hfrMEltWLuzbKQ02Qixh5C/DWiJbdOoaGaidKZ7Mv+cRq5fyxJqemE/MPlARPhl6NgXPHUeyaxzd6/Lk6YHlfXbBA023DYvGMHoKm15NP/nWnZ1V3iLkgOOHZuk80Z4K",
        "public_key": "QnShwT9vRebch3WDu28nqlTaNCU5MaOF1n4VV4Q3K1g=",
        "signature": "WeBTGGAvueivHOo33UKGTgDRw7fF/Hp9+tNZYDlUjc9CIKt/+ksh4X+mVxSMXc2E1chUWqUDME7DFFuDhasmCg=="
      }
    ]
  })JSON",
                              test::Wallet());

  // Assert
  EXPECT_THAT(
      confirmation_tokens,
      ::testing::Optional(::testing::ElementsAre(
          ::testing::FieldsAre(
              cbr::UnblindedToken(
                  R"(IXDCnZnVEJ0orkbZfr2ut2NQPQ0ofdervKBmQ2hyjcClGCjA3/ExbBumO0ua5cxwo//nN0uKQ60kknru8hRXx0DWhwHwuFlxmot8WgVbnQ0XtPx7q9BG0jbI00AJStwN)"),
              cbr::PublicKey("QnShwT9vRebch3WDu28nqlTaNCU5MaOF1n4VV4Q3K1g="),
              /*signature_base64*/
              R"(QDgYBeSL9ZWx8+/EHa3x3/LjVaQfiVu1ix7pnlTEgAzJw4Sc1e48Jyrj0/p/+NPqk8udleb4jZWlWDjy+m7fCA==)"),
          ::testing::FieldsAre(
              cbr::UnblindedToken(
                  R"(hfrMEltWLuzbKQ02Qixh5C/DWiJbdOoaGaidKZ7Mv+cRq5fyxJqemE/MPlARPhl6NgXPHUeyaxzd6/Lk6YHlfXbBA023DYvGMHoKm15NP/nWnZ1V3iLkgOOHZuk80Z4K)"),
              cbr::PublicKey("QnShwT9vRebch3WDu28nqlTaNCU5MaOF1n4VV4Q3K1g="),
              /*signature_base64*/
              R"(WeBTGGAvueivHOo33UKGTgDRw7fF/Hp9+tNZYDlUjc9CIKt/+ksh4X+mVxSMXc2E1chUWqUDME7DFFuDhasmCg==)"))));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationTokensJsonParserTest,
       ParseConfirmationTokensSkipsInvalidSignature) {
  // Act
  std::optional<ConfirmationTokenList> confirmation_tokens =
      ParseConfirmationTokens(R"JSON({
    "unblinded_tokens": [
      {
        "unblinded_token": "IXDCnZnVEJ0orkbZfr2ut2NQPQ0ofdervKBmQ2hyjcClGCjA3/ExbBumO0ua5cxwo//nN0uKQ60kknru8hRXx0DWhwHwuFlxmot8WgVbnQ0XtPx7q9BG0jbI00AJStwN",
        "public_key": "QnShwT9vRebch3WDu28nqlTaNCU5MaOF1n4VV4Q3K1g=",
        "signature": "V7Gilxl5TNv7pTqq8Sftmu+O+HgJ44Byn8PhDkDIwnsgncGiCduuoRMNagUnN7AXalaQdy1GedKj5thKFeyUcQ=="
      }
    ]
  })JSON",
                              test::Wallet());

  // Assert
  EXPECT_THAT(confirmation_tokens, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationTokensJsonParserTest,
       ParseConfirmationTokensSkipsInvalidUnblindedToken) {
  // Act
  std::optional<ConfirmationTokenList> confirmation_tokens =
      ParseConfirmationTokens(R"JSON({
    "unblinded_tokens": [
      {
        "unblinded_token": "INVALID_TOKEN",
        "public_key": "QnShwT9vRebch3WDu28nqlTaNCU5MaOF1n4VV4Q3K1g=",
        "signature": "V7Gilxl5TNv7pTqq8Sftmu+O+HgJ44Byn8PhDkDIwnsgncGiCduuoRMNagUnN7AXalaQdy1GedKj5thKFeyUcQ=="
      }
    ]
  })JSON",
                              test::Wallet());

  // Assert
  EXPECT_THAT(confirmation_tokens, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationTokensJsonParserTest,
       ParseConfirmationTokensSkipsInvalidPublicKey) {
  // Act
  std::optional<ConfirmationTokenList> confirmation_tokens =
      ParseConfirmationTokens(R"JSON({
    "unblinded_tokens": [
      {
        "unblinded_token": "IXDCnZnVEJ0orkbZfr2ut2NQPQ0ofdervKBmQ2hyjcClGCjA3/ExbBumO0ua5cxwo//nN0uKQ60kknru8hRXx0DWhwHwuFlxmot8WgVbnQ0XtPx7q9BG0jbI00AJStwN",
        "public_key": "INVALID_KEY",
        "signature": "V7Gilxl5TNv7pTqq8Sftmu+O+HgJ44Byn8PhDkDIwnsgncGiCduuoRMNagUnN7AXalaQdy1GedKj5thKFeyUcQ=="
      }
    ]
  })JSON",
                              test::Wallet());

  // Assert
  EXPECT_THAT(confirmation_tokens, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationTokensJsonParserTest,
       ParseConfirmationTokensSkipsMissingUnblindedToken) {
  // Act
  std::optional<ConfirmationTokenList> confirmation_tokens =
      ParseConfirmationTokens(R"JSON({
    "unblinded_tokens": [
      {
        "public_key": "QnShwT9vRebch3WDu28nqlTaNCU5MaOF1n4VV4Q3K1g=",
        "signature": "V7Gilxl5TNv7pTqq8Sftmu+O+HgJ44Byn8PhDkDIwnsgncGiCduuoRMNagUnN7AXalaQdy1GedKj5thKFeyUcQ=="
      }
    ]
  })JSON",
                              test::Wallet());

  // Assert
  EXPECT_THAT(confirmation_tokens, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationTokensJsonParserTest,
       ParseConfirmationTokensSkipsMissingPublicKey) {
  // Act
  std::optional<ConfirmationTokenList> confirmation_tokens =
      ParseConfirmationTokens(R"JSON({
    "unblinded_tokens": [
      {
        "unblinded_token": "IXDCnZnVEJ0orkbZfr2ut2NQPQ0ofdervKBmQ2hyjcClGCjA3/ExbBumO0ua5cxwo//nN0uKQ60kknru8hRXx0DWhwHwuFlxmot8WgVbnQ0XtPx7q9BG0jbI00AJStwN",
        "signature": "V7Gilxl5TNv7pTqq8Sftmu+O+HgJ44Byn8PhDkDIwnsgncGiCduuoRMNagUnN7AXalaQdy1GedKj5thKFeyUcQ=="
      }
    ]
  })JSON",
                              test::Wallet());

  // Assert
  EXPECT_THAT(confirmation_tokens, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationTokensJsonParserTest,
       ParseConfirmationTokensSkipsMissingSignature) {
  // Act
  std::optional<ConfirmationTokenList> confirmation_tokens =
      ParseConfirmationTokens(R"JSON({
    "unblinded_tokens": [
      {
        "unblinded_token": "IXDCnZnVEJ0orkbZfr2ut2NQPQ0ofdervKBmQ2hyjcClGCjA3/ExbBumO0ua5cxwo//nN0uKQ60kknru8hRXx0DWhwHwuFlxmot8WgVbnQ0XtPx7q9BG0jbI00AJStwN",
        "public_key": "QnShwT9vRebch3WDu28nqlTaNCU5MaOF1n4VV4Q3K1g="
      }
    ]
  })JSON",
                              test::Wallet());

  // Assert
  EXPECT_THAT(confirmation_tokens, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationTokensJsonParserTest,
       DoNotParseConfirmationTokensIfMissingUnblindedTokensKey) {
  // Act & Assert
  EXPECT_FALSE(
      ParseConfirmationTokens(R"JSON({"other_key": []})JSON", test::Wallet()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationTokensJsonParserTest,
       DoNotParseConfirmationTokensIfMalformedJson) {
  // Act & Assert
  EXPECT_FALSE(ParseConfirmationTokens(test::kMalformedJson, test::Wallet()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationTokensJsonParserTest,
       ParseEmptyConfirmationTokens) {
  // Act & Assert
  EXPECT_THAT(ParseConfirmationTokens(R"JSON({"unblinded_tokens": []})JSON",
                                      test::Wallet()),
              ::testing::Optional(::testing::IsEmpty()));
}

}  // namespace crux_ads::json::reader
