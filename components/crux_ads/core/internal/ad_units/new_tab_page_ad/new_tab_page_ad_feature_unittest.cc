/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/public/ad_units/new_tab_page_ad/new_tab_page_ad_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsNewTabPageAdFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kNewTabPageAdFeature));
}

TEST(CruxAdsNewTabPageAdFeatureTest, MaximumNewTabPageAdsPerHour) {
  // Act & Assert
  EXPECT_EQ(4U, kMaximumNewTabPageAdsPerHour.Get());
}

TEST(CruxAdsNewTabPageAdFeatureTest, MaximumNewTabPageAdsPerDay) {
  // Act & Assert
  EXPECT_EQ(20U, kMaximumNewTabPageAdsPerDay.Get());
}

TEST(CruxAdsNewTabPageAdFeatureTest, NewTabPageAdMinimumWaitTime) {
  // Act & Assert
  EXPECT_EQ(base::Minutes(1), kNewTabPageAdMinimumWaitTime.Get());
}

}  // namespace crux_ads
