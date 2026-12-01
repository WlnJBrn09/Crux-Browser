/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/statement/statement_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsAccountFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kAccountStatementFeature));
}

TEST(CruxAdsAccountFeatureTest, NextPaymentDay) {
  // Act & Assert
  EXPECT_EQ(7, kNextPaymentDay.Get());
}

TEST(CruxAdsAccountFeatureTest, MinEstimatedEarningsMultiplier) {
  // Act & Assert
  EXPECT_DOUBLE_EQ(0.8, kMinEstimatedEarningsMultiplier.Get());
}

}  // namespace crux_ads
