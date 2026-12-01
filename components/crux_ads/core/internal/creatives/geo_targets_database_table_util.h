/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_GEO_TARGETS_DATABASE_TABLE_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_GEO_TARGETS_DATABASE_TABLE_UTIL_H_

#include <string>

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"
#include "third_party/abseil-cpp/absl/container/flat_hash_map.h"
#include "third_party/abseil-cpp/absl/container/flat_hash_set.h"

namespace crux_ads::database::table {

// Appends SQL actions to insert `geo_targets` into the `geo_targets` table.
void InsertGeoTargets(
    const mojom::DBTransactionInfoPtr& mojom_db_transaction,
    const absl::flat_hash_map</*campaign_id*/ std::string,
                              absl::flat_hash_set<std::string>>& geo_targets);

}  // namespace crux_ads::database::table

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_GEO_TARGETS_DATABASE_TABLE_UTIL_H_
