/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/credential_builder.h"

#include "base/test/values_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/challenge_bypass_ristretto_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/unblinded_token.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsCredentialBuilderTest, BuildCredential) {
  // Act
  std::optional<base::DictValue> credential = cbr::MaybeBuildCredential(
      cbr::UnblindedToken(cbr::test::kUnblindedTokenBase64),
      /*payload=*/"definition: the weight of a payload");
  ASSERT_TRUE(credential);

  // Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "signature": "Q85iSA/ixHmLuwABfpbAj6bMKOOddjvt/DG4XsTP9mhR7nbV50e0a/i/zEoch1DmjdG/9LTLFyE0eTSKJvhW7A==",
                      "t": "IXDCnZnVEJ0orkbZfr2ut2NQPQ0ofdervKBmQ2hyjcClGCjA3/ExbBumO0ua5cxwo//nN0uKQ60kknru8hRXxw=="
                    })JSON"),
            *credential);
}

}  // namespace crux_ads
