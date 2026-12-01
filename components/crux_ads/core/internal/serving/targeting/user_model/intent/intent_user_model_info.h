/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_TARGETING_USER_MODEL_INTENT_INTENT_USER_MODEL_INFO_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_TARGETING_USER_MODEL_INTENT_INTENT_USER_MODEL_INFO_H_

#include "crux/components/crux_ads/core/internal/segments/segment_types.h"

namespace crux_ads {

struct IntentUserModelInfo final {
  IntentUserModelInfo();
  explicit IntentUserModelInfo(SegmentList segments);

  IntentUserModelInfo(const IntentUserModelInfo&);
  IntentUserModelInfo& operator=(const IntentUserModelInfo&);

  IntentUserModelInfo(IntentUserModelInfo&&) noexcept;
  IntentUserModelInfo& operator=(IntentUserModelInfo&&) noexcept;

  ~IntentUserModelInfo();

  bool operator==(const IntentUserModelInfo&) const = default;

  SegmentList segments;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_TARGETING_USER_MODEL_INTENT_INTENT_USER_MODEL_INFO_H_
