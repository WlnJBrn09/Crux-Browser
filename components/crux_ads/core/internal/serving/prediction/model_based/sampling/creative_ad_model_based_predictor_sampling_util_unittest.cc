/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/prediction/model_based/sampling/creative_ad_model_based_predictor_sampling_util.h"

#include "crux/components/crux_ads/core/internal/creatives/notification_ads/creative_notification_ad_info.h"
#include "crux/components/crux_ads/core/internal/serving/prediction/model_based/creative_ad_model_based_predictor_info.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsCreativeAdModelBasedPredictorSamplingUtilTest,
     CalculateNormalizingConstantForCreativeAdModelBasedPredictors) {
  // Arrange
  CreativeAdModelBasedPredictorList<CreativeNotificationAdInfo>
      creative_ad_predictors;

  CreativeAdModelBasedPredictorInfo<CreativeNotificationAdInfo>
      creative_ad_predictor_1;
  creative_ad_predictor_1.score = 0.5;
  creative_ad_predictors.push_back(creative_ad_predictor_1);

  CreativeAdModelBasedPredictorInfo<CreativeNotificationAdInfo>
      creative_ad_predictor_2;
  creative_ad_predictor_2.score = 1.0;
  creative_ad_predictors.push_back(creative_ad_predictor_2);

  // Act & Assert
  EXPECT_DOUBLE_EQ(
      1.5, CalculateNormalizingConstantForCreativeAdModelBasedPredictors(
               creative_ad_predictors));
}

}  // namespace crux_ads
