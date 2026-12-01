/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/issuers/token_issuers/payment_token_issuer_util.h"

#include "base/uuid.h"
#include "crux/components/crux_ads/core/internal/account/issuers/issuers_feature.h"
#include "crux/components/crux_ads/core/internal/account/issuers/issuers_info.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsPaymentsIssuerUtilTest : public test::TestBase {};

TEST_F(CruxAdsPaymentsIssuerUtilTest, IsPaymentTokenIssuerValid) {
  // Arrange
  IssuersInfo issuers;
  for (size_t i = 0; i < kMaximumTokenIssuerPublicKeys.Get(); ++i) {
    issuers.payment_token_issuer.public_keys.insert(
        {base::Uuid::GenerateRandomV4().AsLowercaseString(),
         /*bucket_value=*/0.1});
  }

  // Act & Assert
  EXPECT_TRUE(IsPaymentTokenIssuerValid(issuers));
}

TEST_F(CruxAdsPaymentsIssuerUtilTest,
       IsPaymentTokenIssuerInvalidIfExceedsMaximum) {
  // Arrange
  IssuersInfo issuers;
  for (size_t i = 0; i < kMaximumTokenIssuerPublicKeys.Get() + 1; ++i) {
    issuers.payment_token_issuer.public_keys.insert(
        {base::Uuid::GenerateRandomV4().AsLowercaseString(),
         /*bucket_value=*/0.1});
  }

  // Act & Assert
  EXPECT_FALSE(IsPaymentTokenIssuerValid(issuers));
}

TEST_F(CruxAdsPaymentsIssuerUtilTest, IsPaymentTokenIssuerInvalidIfEmpty) {
  // Arrange
  const IssuersInfo issuers;

  // Act & Assert
  EXPECT_FALSE(IsPaymentTokenIssuerValid(issuers));
}

}  // namespace crux_ads
