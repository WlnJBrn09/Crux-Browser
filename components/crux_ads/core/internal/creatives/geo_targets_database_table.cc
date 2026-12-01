/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/creatives/geo_targets_database_table.h"

#include "base/check.h"
#include "crux/components/crux_ads/core/internal/common/database/database_transaction_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

namespace crux_ads::database::table {


void GeoTargets::Create(
    const mojom::DBTransactionInfoPtr& mojom_db_transaction) {
  CHECK(mojom_db_transaction);

  Execute(mojom_db_transaction, R"(
      CREATE TABLE geo_targets (
        campaign_id TEXT NOT NULL,
        geo_target TEXT NOT NULL,
        PRIMARY KEY (
          campaign_id,
          geo_target
        ) ON CONFLICT REPLACE
      ))");
}

void GeoTargets::Migrate(
    const mojom::DBTransactionInfoPtr& mojom_db_transaction,
    int to_version) {
  CHECK(mojom_db_transaction);

  switch (to_version) {
    default: {
      // No migration needed.
      break;
    }
  }
}

}  // namespace crux_ads::database::table
