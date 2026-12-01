/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/catalog/catalog_util.h"

#include "base/test/test_future.h"
#include "crux/components/crux_ads/core/internal/catalog/test/catalog_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/internal/prefs/pref_util.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsCatalogUtilTest : public test::TestBase {};

TEST_F(CruxAdsCatalogUtilTest, ResetCatalog) {
  // Arrange
  SetCatalogId(test::kCatalogId);
  SetCatalogVersion(1);
  SetCatalogPing(base::Hours(1));
  SetCatalogLastUpdated(test::Now());

  // Act
  base::test::TestFuture<bool> test_future;
  ResetCatalog(test_future.GetCallback());
  ASSERT_TRUE(test_future.Get());

  // Assert
  EXPECT_THAT(GetProfileStringPref(prefs::kCatalogId), ::testing::IsEmpty());
  EXPECT_EQ(0, GetProfileIntegerPref(prefs::kCatalogVersion));
  EXPECT_EQ(0, GetProfileInt64Pref(prefs::kCatalogPing));
  EXPECT_TRUE(GetProfileTimePref(prefs::kCatalogLastUpdated).is_null());
}

TEST_F(CruxAdsCatalogUtilTest, CatalogExists) {
  // Arrange
  SetCatalogVersion(1);

  // Act & Assert
  EXPECT_TRUE(DoesCatalogExist());
}

TEST_F(CruxAdsCatalogUtilTest, CatalogDoesNotExist) {
  // Arrange
  SetCatalogVersion(0);

  // Act & Assert
  EXPECT_FALSE(DoesCatalogExist());
}

TEST_F(CruxAdsCatalogUtilTest, CatalogHasChanged) {
  // Arrange
  SetCatalogId(test::kCatalogId);

  // Act & Assert
  EXPECT_TRUE(HasCatalogChanged(
      /*catalog_id=*/"150a9518-4db8-4fba-b104-0c420a1d9c0c"));
}

TEST_F(CruxAdsCatalogUtilTest, CatalogHasNotChanged) {
  // Arrange
  SetCatalogId(test::kCatalogId);

  // Act & Assert
  EXPECT_FALSE(HasCatalogChanged(test::kCatalogId));
}

TEST_F(CruxAdsCatalogUtilTest, CatalogHasExpired) {
  // Arrange
  SetCatalogLastUpdated(test::Now());

  AdvanceClockBy(base::Days(1));

  // Act & Assert
  EXPECT_TRUE(HasCatalogExpired());
}

TEST_F(CruxAdsCatalogUtilTest, CatalogHasNotExpired) {
  // Arrange
  SetCatalogLastUpdated(test::Now());

  AdvanceClockBy(base::Days(1) - base::Milliseconds(1));

  // Act & Assert
  EXPECT_FALSE(HasCatalogExpired());
}

}  // namespace crux_ads
