/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SEGMENTS_SEGMENT_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SEGMENTS_SEGMENT_UTIL_H_

#include <algorithm>
#include <string>

#include "crux/components/crux_ads/core/internal/segments/segment_types.h"

namespace crux_ads {

struct CatalogInfo;

SegmentList GetSegments(const CatalogInfo& catalog);

template <typename T>
SegmentList GetSegments(const T& creative_ads) {
  SegmentList segments;
  segments.reserve(creative_ads.size());

  for (const auto& creative_ad : creative_ads) {
    segments.push_back(creative_ad.segment);
  }

  std::ranges::sort(segments);
  auto to_remove = std::ranges::unique(segments);
  segments.erase(to_remove.begin(), to_remove.end());
  return segments;
}

std::string GetParentSegment(const std::string& segment);
SegmentList GetParentSegments(const SegmentList& segments);

bool HasChildSegment(const std::string& segment);

bool ShouldFilterSegment(const std::string& segment);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SEGMENTS_SEGMENT_UTIL_H_
