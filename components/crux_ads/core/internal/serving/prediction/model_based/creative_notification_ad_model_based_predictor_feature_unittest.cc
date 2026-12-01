/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/prediction/model_based/creative_notification_ad_model_based_predictor_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsCreativeNotificationAdModelBasedPredictorFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(
      kCreativeNotificationAdModelBasedPredictorFeature));
}

TEST(CruxAdsCreativeNotificationAdModelBasedPredictorFeatureTest,
     ChildIntentSegmentAdPredictorWeight) {
  // Act & Assert
  EXPECT_DOUBLE_EQ(1.0, kNotificationAdChildIntentSegmentPredictorWeight.Get());
}

TEST(CruxAdsCreativeNotificationAdModelBasedPredictorFeatureTest,
     ParentIntentSegmentAdPredictorWeight) {
  // Act & Assert
  EXPECT_DOUBLE_EQ(1.0,
                   kNotificationAdParentIntentSegmentPredictorWeight.Get());
}

TEST(CruxAdsCreativeNotificationAdModelBasedPredictorFeatureTest,
     ChildLatentInterestSegmentAdPredictorWeight) {
  // Act & Assert
  EXPECT_DOUBLE_EQ(
      1.0, kNotificationAdChildLatentInterestSegmentPredictorWeight.Get());
}

TEST(CruxAdsCreativeNotificationAdModelBasedPredictorFeatureTest,
     ParentLatentInterestSegmentAdPredictorWeight) {
  // Act & Assert
  EXPECT_DOUBLE_EQ(
      1.0, kNotificationAdParentLatentInterestSegmentPredictorWeight.Get());
}

TEST(CruxAdsCreativeNotificationAdModelBasedPredictorFeatureTest,
     ChildInterestSegmentAdPredictorWeight) {
  // Act & Assert
  EXPECT_DOUBLE_EQ(1.0,
                   kNotificationAdChildInterestSegmentPredictorWeight.Get());
}

TEST(CruxAdsCreativeNotificationAdModelBasedPredictorFeatureTest,
     ParentInterestSegmentAdPredictorWeight) {
  // Act & Assert
  EXPECT_DOUBLE_EQ(1.0,
                   kNotificationAdParentInterestSegmentPredictorWeight.Get());
}

TEST(CruxAdsCreativeNotificationAdModelBasedPredictorFeatureTest,
     UntargetedSegmentAdPredictorWeight) {
  // Act & Assert
  EXPECT_DOUBLE_EQ(0.0001,
                   kNotificationAdUntargetedSegmentPredictorWeight.Get());
}

TEST(CruxAdsCreativeNotificationAdModelBasedPredictorFeatureTest,
     LastSeenAdPredictorWeight) {
  // Act & Assert
  EXPECT_DOUBLE_EQ(0.0, kNotificationAdLastSeenPredictorWeight.Get());
}

}  // namespace crux_ads
