/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/creatives/campaigns_database_table.h"

#include "crux/components/crux_ads/core/internal/creatives/creative_ad_info.h"
#include "crux/components/crux_ads/core/internal/creatives/test/creative_ad_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads::database::table {

TEST(CruxAdsCampaignsDatabaseTableTest, InsertEmptyCampaigns) {
  // Arrange
  mojom::DBTransactionInfoPtr mojom_db_transaction =
      mojom::DBTransactionInfo::New();
  Campaigns database_table;

  // Act
  database_table.Insert(mojom_db_transaction, /*creative_ads=*/{});

  // Assert
  EXPECT_THAT(mojom_db_transaction->actions, ::testing::IsEmpty());
}

TEST(CruxAdsCampaignsDatabaseTableTest, InsertCampaigns) {
  // Arrange
  mojom::DBTransactionInfoPtr mojom_db_transaction =
      mojom::DBTransactionInfo::New();
  Campaigns database_table;

  // Act
  database_table.Insert(mojom_db_transaction,
                        /*creative_ads=*/{test::BuildCreativeAd(false)});

  // Assert
  EXPECT_THAT(mojom_db_transaction->actions, ::testing::SizeIs(5));
}

}  // namespace crux_ads::database::table
