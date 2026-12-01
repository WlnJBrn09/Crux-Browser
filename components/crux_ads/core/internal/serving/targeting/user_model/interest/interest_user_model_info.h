/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_TARGETING_USER_MODEL_INTEREST_INTEREST_USER_MODEL_INFO_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_TARGETING_USER_MODEL_INTEREST_INTEREST_USER_MODEL_INFO_H_

#include "crux/components/crux_ads/core/internal/segments/segment_types.h"

namespace crux_ads {

struct InterestUserModelInfo final {
  InterestUserModelInfo();
  explicit InterestUserModelInfo(SegmentList segments);

  InterestUserModelInfo(const InterestUserModelInfo&);
  InterestUserModelInfo& operator=(const InterestUserModelInfo&);

  InterestUserModelInfo(InterestUserModelInfo&&) noexcept;
  InterestUserModelInfo& operator=(InterestUserModelInfo&&) noexcept;

  ~InterestUserModelInfo();

  bool operator==(const InterestUserModelInfo&) const = default;

  SegmentList segments;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_TARGETING_USER_MODEL_INTEREST_INTEREST_USER_MODEL_INFO_H_
