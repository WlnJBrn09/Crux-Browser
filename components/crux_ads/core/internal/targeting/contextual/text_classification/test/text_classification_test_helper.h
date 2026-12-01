/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_TARGETING_CONTEXTUAL_TEXT_CLASSIFICATION_TEST_TEXT_CLASSIFICATION_TEST_HELPER_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_TARGETING_CONTEXTUAL_TEXT_CLASSIFICATION_TEST_TEXT_CLASSIFICATION_TEST_HELPER_H_

#include "crux/components/crux_ads/core/internal/segments/segment_types.h"
#include "crux/components/crux_ads/core/internal/targeting/contextual/text_classification/resource/text_classification_resource.h"
#include "crux/components/crux_ads/core/internal/targeting/contextual/text_classification/text_classification_processor.h"

namespace crux_ads::test {

class TextClassificationHelper final {
 public:
  TextClassificationHelper();

  TextClassificationHelper(const TextClassificationHelper&) = delete;
  TextClassificationHelper& operator=(const TextClassificationHelper&) = delete;

  ~TextClassificationHelper();

  void Simulate();

  static SegmentList Expectation();

 private:
  TextClassificationResource resource_;
  TextClassificationProcessor processor_;
};

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_TARGETING_CONTEXTUAL_TEXT_CLASSIFICATION_TEST_TEXT_CLASSIFICATION_TEST_HELPER_H_
