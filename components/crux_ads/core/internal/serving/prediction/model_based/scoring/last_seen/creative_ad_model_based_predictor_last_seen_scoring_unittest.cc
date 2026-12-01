/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/prediction/model_based/scoring/last_seen/creative_ad_model_based_predictor_last_seen_scoring.h"

#include "base/time/time.h"
#include "crux/components/crux_ads/core/internal/serving/prediction/model_based/input_variable/last_seen/creative_ad_model_based_predictor_last_seen_input_variable_info.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsCreativeAdModelBasedPredictorLastSeenScoringTest,
     ComputeLastSeenScore) {
  // Arrange
  CreativeAdModelBasedPredictorLastSeenInputVariableInfo
      last_seen_input_variable;
  last_seen_input_variable.value = base::Hours(7);

  // Act & Assert
  EXPECT_DOUBLE_EQ(0.0, ComputeLastSeenScore(last_seen_input_variable));
}

TEST(CruxAdsCreativeAdModelBasedPredictorLastSeenScoringTest,
     ComputeNeverSeenScore) {
  // Arrange
  CreativeAdModelBasedPredictorLastSeenInputVariableInfo
      last_seen_input_variable;

  // Act & Assert
  EXPECT_DOUBLE_EQ(0.0, ComputeLastSeenScore(last_seen_input_variable));
}

TEST(CruxAdsCreativeAdModelBasedPredictorLastSeenScoringTest,
     ComputeLastSeenScoreIfExceeds1Day) {
  // Arrange
  CreativeAdModelBasedPredictorLastSeenInputVariableInfo
      last_seen_input_variable;
  last_seen_input_variable.value = base::Days(1) + base::Milliseconds(1);

  // Act & Assert
  EXPECT_DOUBLE_EQ(0.0, ComputeLastSeenScore(last_seen_input_variable));
}

}  // namespace crux_ads
