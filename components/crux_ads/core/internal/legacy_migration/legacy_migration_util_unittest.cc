/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/legacy_migration/legacy_migration_util.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "testing/gmock/include/gmock/gmock.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsLegacyMigrationUtilTest : public test::TestBase {};

TEST_F(CruxAdsLegacyMigrationUtilTest, DeleteFile) {
  // Arrange
  EXPECT_CALL(ads_client_mock_, Remove("foo.json", ::testing::_ /*callback=*/));

  // Act & Assert
  MaybeDeleteFile("foo.json");
}

}  // namespace crux_ads
