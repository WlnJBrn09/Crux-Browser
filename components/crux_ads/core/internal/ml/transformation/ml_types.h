/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

// Prediction type alias separated from the Transformation base class so that
// consumers needing only PredictionMap do not pull in the class definition.

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ML_TRANSFORMATION_ML_TYPES_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ML_TRANSFORMATION_ML_TYPES_H_

#include <string>

#include "third_party/abseil-cpp/absl/container/flat_hash_map.h"

namespace crux_ads::ml {

using PredictionMap =
    absl::flat_hash_map</*class*/ std::string, /*prediction*/ double>;

}  // namespace crux_ads::ml

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ML_TRANSFORMATION_ML_TYPES_H_
