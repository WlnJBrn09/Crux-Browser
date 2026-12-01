/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ML_PIPELINE_PIPELINE_INFO_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ML_PIPELINE_PIPELINE_INFO_H_

#include <optional>
#include <string>

#include "crux/components/crux_ads/core/internal/ml/model/linear/linear.h"
#include "crux/components/crux_ads/core/internal/ml/model/neural/neural.h"
#include "crux/components/crux_ads/core/internal/ml/transformation/transformation.h"

namespace crux_ads::ml::pipeline {

struct PipelineInfo final {
  PipelineInfo();
  PipelineInfo(std::string locale,
               TransformationVector transformations,
               std::optional<LinearModel> linear_model,
               std::optional<NeuralModel> neural_model);

  PipelineInfo(PipelineInfo&&) noexcept;
  PipelineInfo& operator=(PipelineInfo&&) noexcept;

  ~PipelineInfo();

  std::string locale;
  TransformationVector transformations;
  std::optional<LinearModel> linear_model;
  std::optional<NeuralModel> neural_model;
};

}  // namespace crux_ads::ml::pipeline

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ML_PIPELINE_PIPELINE_INFO_H_
