/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/prediction/model_based/weight/creative_notification_ad_model_based_predictor_weights_builder.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/serving/prediction/model_based/weight/creative_ad_model_based_predictor_weights_info.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsCreativeNotificationAdModelBasedPredictorWeightsBuilderTest
    : public test::TestBase {};

TEST_F(CruxAdsCreativeNotificationAdModelBasedPredictorWeightsBuilderTest,
       BuildCreativeNotificationAdModelBasedPredictorWeights) {
  // Act
  const CreativeAdModelBasedPredictorWeightsInfo weights =
      BuildCreativeNotificationAdModelBasedPredictorWeights();

  // Assert
  CreativeAdModelBasedPredictorWeightsInfo expected_weights;
  expected_weights.intent_segment.child = 1.0;
  expected_weights.intent_segment.parent = 1.0;
  expected_weights.latent_interest_segment.child = 1.0;
  expected_weights.latent_interest_segment.parent = 1.0;
  expected_weights.interest_segment.child = 1.0;
  expected_weights.interest_segment.parent = 1.0;
  expected_weights.untargeted_segment = 0.0001;
  expected_weights.last_seen_ad = 0.0;
  EXPECT_EQ(expected_weights, weights);
}

}  // namespace crux_ads
