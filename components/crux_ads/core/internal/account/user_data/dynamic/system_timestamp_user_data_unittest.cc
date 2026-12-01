/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_data/dynamic/system_timestamp_user_data.h"

#include "base/test/values_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsSystemTimestampUserDataTest : public test::TestBase {};

TEST_F(CruxAdsSystemTimestampUserDataTest, BuildSystemTimestampUserData) {
  // Arrange
  AdvanceClockTo(test::TimeFromUTCString("November 18 2020 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "systemTimestamp": "2020-11-18T12:00:00.000Z"
                    })JSON"),
            BuildSystemTimestampUserData());
}

TEST_F(CruxAdsSystemTimestampUserDataTest,
       DoNotBuildSystemTimestampUserDataForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
  EXPECT_THAT(BuildSystemTimestampUserData(), ::testing::IsEmpty());
}

}  // namespace crux_ads
