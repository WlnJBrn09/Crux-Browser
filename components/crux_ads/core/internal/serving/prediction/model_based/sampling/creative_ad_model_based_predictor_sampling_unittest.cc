/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/prediction/model_based/sampling/creative_ad_model_based_predictor_sampling.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/creatives/notification_ads/creative_notification_ad_info.h"
#include "crux/components/crux_ads/core/internal/creatives/notification_ads/test/creative_notification_ad_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsCreativeAdModelBasedPredictorSamplingTest
    : public test::TestBase {};

TEST_F(CruxAdsCreativeAdModelBasedPredictorSamplingTest, SampleCreativeAd) {
  // Arrange
  CreativeAdModelBasedPredictorList<CreativeNotificationAdInfo>
      creative_ad_predictors;

  CreativeAdModelBasedPredictorInfo<CreativeNotificationAdInfo>
      creative_ad_predictor;
  creative_ad_predictor.creative_ad =
      test::BuildCreativeNotificationAd(/*use_random_uuids=*/true);
  creative_ad_predictor.score = 1.0;
  creative_ad_predictors.push_back(creative_ad_predictor);

  // Act & Assert
  EXPECT_EQ(creative_ad_predictor.creative_ad,
            MaybeSampleCreativeAd(creative_ad_predictors));
}

TEST_F(CruxAdsCreativeAdModelBasedPredictorSamplingTest,
       DeterministicallySampleCreativeAdWhenOneNonZeroScore) {
  // Arrange
  CreativeAdModelBasedPredictorList<CreativeNotificationAdInfo>
      creative_ad_predictors;

  CreativeAdModelBasedPredictorInfo<CreativeNotificationAdInfo>
      creative_ad_predictor_1;
  creative_ad_predictor_1.creative_ad =
      test::BuildCreativeNotificationAd(/*use_random_uuids=*/true);
  creative_ad_predictor_1.score = 0.0;
  creative_ad_predictors.push_back(creative_ad_predictor_1);

  CreativeAdModelBasedPredictorInfo<CreativeNotificationAdInfo>
      creative_ad_predictor_2;
  creative_ad_predictor_2.creative_ad =
      test::BuildCreativeNotificationAd(/*use_random_uuids=*/true);
  creative_ad_predictor_2.score = 1.0;
  creative_ad_predictors.push_back(creative_ad_predictor_2);

  CreativeAdModelBasedPredictorInfo<CreativeNotificationAdInfo>
      creative_ad_predictor_3;
  creative_ad_predictor_3.creative_ad =
      test::BuildCreativeNotificationAd(/*use_random_uuids=*/true);
  creative_ad_predictor_3.score = 0.0;
  creative_ad_predictors.push_back(creative_ad_predictor_3);

  // Act & Assert
  for (size_t i = 0; i < 10; ++i) {
    EXPECT_EQ(creative_ad_predictor_2.creative_ad,
              MaybeSampleCreativeAd(creative_ad_predictors));
  }
}

TEST_F(CruxAdsCreativeAdModelBasedPredictorSamplingTest,
       ProbabilisticallySampleCreativeAd) {
  // Arrange
  CreativeAdModelBasedPredictorList<CreativeNotificationAdInfo>
      creative_ad_predictors;

  CreativeAdModelBasedPredictorInfo<CreativeNotificationAdInfo>
      creative_ad_predictor_1;
  creative_ad_predictor_1.creative_ad =
      test::BuildCreativeNotificationAd(/*use_random_uuids=*/true);
  creative_ad_predictor_1.score = 3.0;
  creative_ad_predictors.push_back(creative_ad_predictor_1);

  CreativeAdModelBasedPredictorInfo<CreativeNotificationAdInfo>
      creative_ad_predictor_2;
  creative_ad_predictor_2.creative_ad =
      test::BuildCreativeNotificationAd(/*use_random_uuids=*/true);
  creative_ad_predictor_2.score = 3.0;
  creative_ad_predictors.push_back(creative_ad_predictor_2);

  // Act & Assert
  size_t creative_ad_1_count = 0;
  size_t creative_ad_2_count = 0;

  for (size_t i = 0; i < 25; ++i) {
    // P(X>1) > 0.99999999 with X~Bin(n=25, p=0.5), i.e. less than 1 in 100M
    // tests are expected to fail.
    std::optional<CreativeNotificationAdInfo> creative_ad =
        MaybeSampleCreativeAd(creative_ad_predictors);
    ASSERT_TRUE(creative_ad);

    if (creative_ad->creative_instance_id ==
        creative_ad_predictor_1.creative_ad.creative_instance_id) {
      ++creative_ad_1_count;
    } else if (creative_ad->creative_instance_id ==
               creative_ad_predictor_2.creative_ad.creative_instance_id) {
      ++creative_ad_2_count;
    }
  }

  EXPECT_NE(0U, creative_ad_1_count);
  EXPECT_NE(0U, creative_ad_2_count);
}

TEST_F(CruxAdsCreativeAdModelBasedPredictorSamplingTest,
       DoNotSampleCreativeAd) {
  // Arrange
  CreativeAdModelBasedPredictorList<CreativeNotificationAdInfo>
      creative_ad_predictors;

  CreativeAdModelBasedPredictorInfo<CreativeNotificationAdInfo>
      creative_ad_predictor;
  creative_ad_predictor.creative_ad =
      test::BuildCreativeNotificationAd(/*use_random_uuids=*/true);
  creative_ad_predictor.score = 0.0;
  creative_ad_predictors.push_back(creative_ad_predictor);

  // Act & Assert
  EXPECT_FALSE(MaybeSampleCreativeAd(creative_ad_predictors));
}

}  // namespace crux_ads
