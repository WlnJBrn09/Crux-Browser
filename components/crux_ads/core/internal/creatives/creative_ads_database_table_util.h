/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CREATIVE_ADS_DATABASE_TABLE_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CREATIVE_ADS_DATABASE_TABLE_UTIL_H_

#include "crux/components/crux_ads/core/internal/creatives/creative_ad_info.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads::database::table {

CreativeAdInfo CreativeAdFromMojomRow(const mojom::DBRowInfoPtr& mojom_db_row);

// Appends SQL actions to insert `creative_ads` into the `creative_ads` table.
void InsertCreativeAds(const mojom::DBTransactionInfoPtr& mojom_db_transaction,
                       const CreativeAdList& creative_ads);

}  // namespace crux_ads::database::table

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CREATIVE_ADS_DATABASE_TABLE_UTIL_H_
