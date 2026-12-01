/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_ELIGIBLE_ADS_PACING_PACING_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_ELIGIBLE_ADS_PACING_PACING_H_

#include "base/trace_event/trace_event.h"
#include "crux/components/crux_ads/core/internal/serving/eligible_ads/pacing/pacing_util.h"
#include "crux/components/crux_ads/core/public/ads_constants.h"

namespace crux_ads {

struct CreativeAdInfo;

template <typename T>
void PaceCreativeAds(T& creative_ads) {
  TRACE_EVENT(kTraceEventCategory, "Pacing::PaceCreativeAds", "creative_ads",
              creative_ads.size());

  std::erase_if(creative_ads, [](const CreativeAdInfo& creative_ad) {
    return ShouldPaceAd(creative_ad);
  });
}

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_ELIGIBLE_ADS_PACING_PACING_H_
