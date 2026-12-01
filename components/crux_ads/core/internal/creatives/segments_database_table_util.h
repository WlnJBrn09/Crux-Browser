/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_SEGMENTS_DATABASE_TABLE_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_SEGMENTS_DATABASE_TABLE_UTIL_H_

#include <string>

#include "base/containers/flat_set.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"
#include "third_party/abseil-cpp/absl/container/flat_hash_map.h"

namespace crux_ads::database::table {

// Appends SQL actions to insert `segments` into the `segments` table.
void InsertSegments(
    const mojom::DBTransactionInfoPtr& mojom_db_transaction,
    const absl::flat_hash_map</*creative_set_id*/ std::string,
                              base::flat_set<std::string>>& segments);

}  // namespace crux_ads::database::table

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_SEGMENTS_DATABASE_TABLE_UTIL_H_
