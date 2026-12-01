/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/ad_units/search_result_ad/search_result_ad_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsSearchResultAdFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kSearchResultAdFeature));
}

TEST(CruxAdsSearchResultAdFeatureTest, MaximumSearchResultAdsPerHour) {
  // Act & Assert
  EXPECT_EQ(0U, kMaximumSearchResultAdsPerHour.Get());
}

TEST(CruxAdsSearchResultAdFeatureTest, MaximumSearchResultAdsPerDay) {
  // Act & Assert
  EXPECT_EQ(0U, kMaximumSearchResultAdsPerDay.Get());
}

}  // namespace crux_ads
