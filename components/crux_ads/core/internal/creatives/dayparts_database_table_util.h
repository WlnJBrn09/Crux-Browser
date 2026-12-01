/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_DAYPARTS_DATABASE_TABLE_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_DAYPARTS_DATABASE_TABLE_UTIL_H_

#include <string>

#include "base/containers/flat_set.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"
#include "third_party/abseil-cpp/absl/container/flat_hash_map.h"

namespace crux_ads {

struct CreativeDaypartInfo;

namespace database::table {

// Appends SQL actions to insert `dayparts` into the `dayparts` table.
void InsertDayparts(
    const mojom::DBTransactionInfoPtr& mojom_db_transaction,
    const absl::flat_hash_map</*campaign_id*/ std::string,
                              base::flat_set<CreativeDaypartInfo>>& dayparts);

}  // namespace database::table

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_DAYPARTS_DATABASE_TABLE_UTIL_H_
