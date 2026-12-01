/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_attention/user_activity/user_activity_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsUserActivityFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kUserActivityFeature));
}

TEST(CruxAdsUserActivityFeatureTest, MaximumUserActivityEvents) {
  // Act & Assert
  EXPECT_EQ(3'600U, kMaximumUserActivityEvents.Get());
}

TEST(CruxAdsUserActivityFeatureTest, UserActivityTriggers) {
  // Act & Assert
  EXPECT_EQ(
      "0D0B14110D0B14110D0B14110D0B1411=-1.0;0D0B1411070707=-1.0;07070707=-1.0",
      kUserActivityTriggers.Get());
}

TEST(CruxAdsUserActivityFeatureTest, UserActivityTimeWindow) {
  // Act & Assert
  EXPECT_EQ(base::Minutes(15), kUserActivityTimeWindow.Get());
}

TEST(CruxAdsUserActivityFeatureTest, UserActivityThreshold) {
  // Act & Assert
  EXPECT_DOUBLE_EQ(0.0, kUserActivityThreshold.Get());
}

}  // namespace crux_ads
