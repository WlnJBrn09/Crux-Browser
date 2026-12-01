/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_data/dynamic/diagnostic_id_user_data.h"

#include "base/test/values_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/profile_pref_value_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/test_constants.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsDiagnosticIdUserDataTest : public test::TestBase {};

TEST_F(CruxAdsDiagnosticIdUserDataTest, BuildDiagnosticIdUserData) {
  // Arrange
  test::SetProfileStringPrefValue(prefs::kDiagnosticId, test::kDiagnosticId);

  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "diagnosticId": "c1298fde-7fdb-401f-a3ce-0b58fe86e6e2"
                    })JSON"),
            BuildDiagnosticIdUserData());
}

TEST_F(CruxAdsDiagnosticIdUserDataTest,
       DoNotBuildDiagnosticIdUserDataForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  test::SetProfileStringPrefValue(prefs::kDiagnosticId, test::kDiagnosticId);

  // Act & Assert
  EXPECT_THAT(BuildDiagnosticIdUserData(), ::testing::IsEmpty());
}

TEST_F(CruxAdsDiagnosticIdUserDataTest,
       DoNotBuildDiagnosticUserDataIfDiagnosticIdIsInvalid) {
  // Arrange
  test::SetProfileStringPrefValue(prefs::kDiagnosticId, "INVALID");

  // Act & Assert
  EXPECT_THAT(BuildDiagnosticIdUserData(), ::testing::IsEmpty());
}

TEST_F(CruxAdsDiagnosticIdUserDataTest,
       DoNotBuildDiagnosticIdUserDataIfDiagnosticIdIsEmpty) {
  // Arrange
  test::SetProfileStringPrefValue(prefs::kDiagnosticId, "");

  // Act & Assert
  EXPECT_THAT(BuildDiagnosticIdUserData(), ::testing::IsEmpty());
}

}  // namespace crux_ads
