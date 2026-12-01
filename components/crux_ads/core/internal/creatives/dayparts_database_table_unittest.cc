/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/creatives/creative_daypart_info.h"
#include "crux/components/crux_ads/core/internal/creatives/dayparts_database_table_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads::database::table {

TEST(CruxAdsDayPartsDatabaseTableTest, InsertEmptyDayparts) {
  // Arrange
  mojom::DBTransactionInfoPtr mojom_db_transaction =
      mojom::DBTransactionInfo::New();

  // Act
  InsertDayparts(mojom_db_transaction, /*dayparts=*/{});

  // Assert
  EXPECT_THAT(mojom_db_transaction->actions, ::testing::IsEmpty());
}

TEST(CruxAdsDayPartsDatabaseTableTest, InsertDayparts) {
  // Arrange
  mojom::DBTransactionInfoPtr mojom_db_transaction =
      mojom::DBTransactionInfo::New();

  // Act
  InsertDayparts(mojom_db_transaction,
                 /*dayparts=*/{{"foo", {CreativeDaypartInfo{}}}});

  // Assert
  EXPECT_THAT(mojom_db_transaction->actions, ::testing::SizeIs(1));
}

}  // namespace crux_ads::database::table
