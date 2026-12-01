/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/utility/redeem_payment_tokens/user_data/redeem_payment_tokens_user_data_builder.h"

#include "base/test/values_test_util.h"
#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/test/payment_tokens_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsRedeemPaymentTokensUserDataBuilderTest : public test::TestBase {};

TEST_F(CruxAdsRedeemPaymentTokensUserDataBuilderTest, BuildUserData) {
  // Act & Assert
  EXPECT_EQ(
      base::test::ParseJsonDict(R"JSON(
          {
            "platform": "windows",
            "totals": [
              {
                "ad_format": "ad_notification",
                "view": 2
              }
            ]
          })JSON"),
      BuildRedeemPaymentTokensUserData(test::BuildPaymentTokens(/*count=*/2)));
}

}  // namespace crux_ads
