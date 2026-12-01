/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_AD_HISTORY_BUILDER_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_AD_HISTORY_BUILDER_UTIL_H_

#include <string>

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

struct AdHistoryItemInfo;
struct AdInfo;

AdHistoryItemInfo BuildAdHistoryItem(
    const AdInfo& ad,
    mojom::ConfirmationType mojom_confirmation_type,
    const std::string& title,
    const std::string& description);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_AD_HISTORY_BUILDER_UTIL_H_
