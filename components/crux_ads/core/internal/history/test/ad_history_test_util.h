/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_TEST_AD_HISTORY_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_TEST_AD_HISTORY_TEST_UTIL_H_

#include <vector>

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"
#include "crux/components/crux_ads/core/public/history/ad_history_item_info.h"

namespace crux_ads::test {

AdHistoryItemInfo BuildAdHistoryItem(
    mojom::AdType mojom_ad_type,
    mojom::ConfirmationType mojom_confirmation_type,
    bool use_random_uuids);

AdHistoryList BuildAdHistory(
    mojom::AdType mojom_ad_type,
    const std::vector<mojom::ConfirmationType>& mojom_confirmation_types,
    bool use_random_uuids);

AdHistoryList BuildAdHistoryForSamePlacement(
    mojom::AdType mojom_ad_type,
    const std::vector<mojom::ConfirmationType>& mojom_confirmation_types,
    bool use_random_uuids);

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_TEST_AD_HISTORY_TEST_UTIL_H_
