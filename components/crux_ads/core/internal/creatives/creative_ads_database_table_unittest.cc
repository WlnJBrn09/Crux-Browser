/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/creatives/creative_ads_database_table.h"

#include "base/test/test_future.h"
#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/creatives/creative_ad_info.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads::database::table {

class CruxAdsCreativeAdsDatabaseTableTest : public test::TestBase {};

TEST_F(CruxAdsCreativeAdsDatabaseTableTest,
       DoNotGetCreativeAdForMissingCreativeInstanceId) {
  // Act & Assert
  base::test::TestFuture<bool, std::string, CreativeAdInfo> test_future;
  const CreativeAds database_table;
  database_table.GetForCreativeInstanceId(
      test::kMissingCreativeInstanceId,
      test_future
          .GetCallback<bool, const std::string&, const CreativeAdInfo&>());
  const auto [success, creative_instance_id, creative_ad] = test_future.Take();
  EXPECT_FALSE(success);
}

}  // namespace crux_ads::database::table
