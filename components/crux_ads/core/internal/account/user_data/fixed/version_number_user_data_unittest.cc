/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_data/fixed/version_number_user_data.h"

#include "base/test/values_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsVersionNumberUserDataTest : public test::TestBase {};

TEST_F(CruxAdsVersionNumberUserDataTest, BuildVersionNumberUserData) {
  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "versionNumber": "1.2.0.0"
                    })JSON"),
            BuildVersionNumberUserData());
}

TEST_F(CruxAdsVersionNumberUserDataTest,
       BuildVersionNumberUserDataForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "versionNumber": "1.2.0.0"
                    })JSON"),
            BuildVersionNumberUserData());
}

}  // namespace crux_ads
