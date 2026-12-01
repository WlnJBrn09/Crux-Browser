/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/verification_key.h"

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/verification_key_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/verification_signature_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/verification_signature.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

namespace {
constexpr char kMessage[] = "The quick brown fox jumps over the lazy dog";
}  // namespace

class CruxAdsVerificationKeyTest : public test::TestBase {};

TEST_F(CruxAdsVerificationKeyTest, Sign) {
  // Arrange
  cbr::VerificationKey verification_key = cbr::test::GetVerificationKey();

  // Act & Assert
  EXPECT_EQ(cbr::test::GetVerificationSignature(),
            verification_key.Sign(kMessage));
}

TEST_F(CruxAdsVerificationKeyTest, Verify) {
  // Arrange
  cbr::VerificationKey verification_key = cbr::test::GetVerificationKey();

  // Act & Assert
  EXPECT_TRUE(
      verification_key.Verify(cbr::test::GetVerificationSignature(), kMessage));
}

TEST_F(CruxAdsVerificationKeyTest,
       FailToVerifyWithInvalidVerificationSignature) {
  // Arrange
  cbr::VerificationKey verification_key = cbr::test::GetVerificationKey();

  // Act & Assert
  EXPECT_FALSE(verification_key.Verify(
      cbr::test::GetInvalidVerificationSignature(), kMessage));
}

}  // namespace crux_ads
