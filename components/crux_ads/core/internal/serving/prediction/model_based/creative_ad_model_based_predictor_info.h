/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PREDICTION_MODEL_BASED_CREATIVE_AD_MODEL_BASED_PREDICTOR_INFO_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PREDICTION_MODEL_BASED_CREATIVE_AD_MODEL_BASED_PREDICTOR_INFO_H_

#include <vector>

#include "crux/components/crux_ads/core/internal/serving/prediction/model_based/input_variable/creative_ad_model_based_predictor_input_variable_info.h"

namespace crux_ads {

template <typename T>
struct CreativeAdModelBasedPredictorInfo final {
  bool operator==(const CreativeAdModelBasedPredictorInfo<T>&) const = default;

  T creative_ad;
  CreativeAdModelBasedPredictorInputVariableInfo input_variable;
  double score = 0.0;
};

template <typename T>
using CreativeAdModelBasedPredictorList =
    std::vector<CreativeAdModelBasedPredictorInfo<T>>;

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PREDICTION_MODEL_BASED_CREATIVE_AD_MODEL_BASED_PREDICTOR_INFO_H_
