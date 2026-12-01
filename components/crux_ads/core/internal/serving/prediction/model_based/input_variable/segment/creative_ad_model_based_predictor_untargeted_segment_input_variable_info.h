/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PREDICTION_MODEL_BASED_INPUT_VARIABLE_SEGMENT_CREATIVE_AD_MODEL_BASED_PREDICTOR_UNTARGETED_SEGMENT_INPUT_VARIABLE_INFO_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PREDICTION_MODEL_BASED_INPUT_VARIABLE_SEGMENT_CREATIVE_AD_MODEL_BASED_PREDICTOR_UNTARGETED_SEGMENT_INPUT_VARIABLE_INFO_H_

namespace crux_ads {

struct CreativeAdModelBasedPredictorUntargetedSegmentInputVariableInfo final {
  bool operator==(
      const CreativeAdModelBasedPredictorUntargetedSegmentInputVariableInfo&)
      const = default;

  // Whether the creative ad is untargeted.
  bool value = false;
  double weight = 0.0001;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PREDICTION_MODEL_BASED_INPUT_VARIABLE_SEGMENT_CREATIVE_AD_MODEL_BASED_PREDICTOR_UNTARGETED_SEGMENT_INPUT_VARIABLE_INFO_H_
