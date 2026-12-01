/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SERP_METRICS_SERP_METRIC_TYPE_H_
#define CRUX_COMPONENTS_SERP_METRICS_SERP_METRIC_TYPE_H_

namespace serp_metrics {

enum class SerpMetricType {
  kUndefined,
  kCrux,
  kGoogle,
  kOther,
};

}  // namespace serp_metrics

#endif  // CRUX_COMPONENTS_SERP_METRICS_SERP_METRIC_TYPE_H_
