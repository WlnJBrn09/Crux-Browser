/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/public/user_attention/user_idle_detection/user_idle_detection_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsUserIdleDetectionFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kUserIdleDetectionFeature));
}

TEST(CruxAdsUserIdleDetectionFeatureTest, UserIdleDetectionThreshold) {
  // Act & Assert
  EXPECT_EQ(base::Seconds(5), kUserIdleDetectionThreshold.Get());
}

TEST(CruxAdsUserIdleDetectionFeatureTest, MaximumUserIdleDetectionTime) {
  // Act & Assert
  EXPECT_EQ(base::Seconds(0), kMaximumUserIdleDetectionTime.Get());
}

TEST(CruxAdsUserIdleDetectionFeatureTest, ShouldDetectScreenWasLocked) {
  // Act & Assert
  EXPECT_FALSE(kShouldDetectScreenWasLocked.Get());
}

}  // namespace crux_ads
