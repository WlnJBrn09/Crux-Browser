/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/eligible_ads/eligible_ads_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsEligibleAdFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kEligibleAdFeature));
}

TEST(CruxAdsEligibleAdFeatureTest, SiteHistoryMaxCount) {
  // Act & Assert
  EXPECT_EQ(5'000, kSiteHistoryMaxCount.Get());
}

TEST(CruxAdsEligibleAdFeatureTest, SiteHistoryRecentDayRange) {
  // Act & Assert
  EXPECT_EQ(180, kSiteHistoryRecentDayRange.Get());
}

}  // namespace crux_ads
