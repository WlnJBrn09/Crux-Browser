/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/utility/redeem_confirmation/reward/redeem_reward_confirmation_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsRedeemRewardConfirmationFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kRedeemRewardConfirmationFeature));
}

TEST(CruxAdsRedeemRewardConfirmationFeatureTest, FetchPaymentTokenAfter) {
  // Act & Assert
  EXPECT_EQ(base::Seconds(3), kFetchPaymentTokenAfter.Get());
}

}  // namespace crux_ads
