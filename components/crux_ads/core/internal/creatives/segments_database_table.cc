/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/creatives/segments_database_table.h"

#include "base/check.h"
#include "crux/components/crux_ads/core/internal/common/database/database_transaction_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

namespace crux_ads::database::table {


void Segments::Create(const mojom::DBTransactionInfoPtr& mojom_db_transaction) {
  CHECK(mojom_db_transaction);

  Execute(mojom_db_transaction, R"(
      CREATE TABLE segments (
        creative_set_id TEXT NOT NULL,
        segment TEXT NOT NULL,
        PRIMARY KEY (
          creative_set_id,
          segment
        ) ON CONFLICT REPLACE
      ))");
}

void Segments::Migrate(const mojom::DBTransactionInfoPtr& mojom_db_transaction,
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
