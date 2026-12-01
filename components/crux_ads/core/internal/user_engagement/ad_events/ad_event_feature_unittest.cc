/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/ad_event_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsAdEventFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kAdEventFeature));
}

TEST(CruxAdsAdEventFeatureTest, DeduplicateViewedAdEventFor) {
  // Act & Assert
  EXPECT_EQ(base::Seconds(0), kDeduplicateViewedAdEventFor.Get());
}

TEST(CruxAdsAdEventFeatureTest, DeduplicateClickedAdEventFor) {
  // Act & Assert
  EXPECT_EQ(base::Seconds(1), kDeduplicateClickedAdEventFor.Get());
}

}  // namespace crux_ads
