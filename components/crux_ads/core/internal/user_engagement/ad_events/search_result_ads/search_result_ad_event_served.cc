/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/search_result_ads/search_result_ad_event_served.h"

#include <utility>

#include "crux/components/crux_ads/core/internal/ad_units/search_result_ad/search_result_ad_info.h"
#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/ad_events.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

namespace crux_ads {

void SearchResultAdEventServed::FireEvent(const SearchResultAdInfo& ad,
                                          ResultCallback callback) {
  RecordAdEvent(ad, mojom::ConfirmationType::kServedImpression,
                std::move(callback));
}

}  // namespace crux_ads
