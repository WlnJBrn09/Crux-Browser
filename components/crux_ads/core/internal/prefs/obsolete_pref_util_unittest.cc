/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/public/prefs/obsolete_pref_util.h"

#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#include "crux/components/crux_ads/core/public/prefs/pref_registry.h"
#include "components/prefs/testing_pref_service.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_all_unit_tests --filter=CruxAds*

namespace crux_ads {

namespace {

constexpr char kObsoleteOptedInToNotificationAds[] = "crux.crux_ads.enabled";

}  // namespace

class CruxAdsObsoletePrefUtilTest : public ::testing::Test {
 public:
  CruxAdsObsoletePrefUtilTest() {
    RegisterProfilePrefs(prefs_.registry());
    RegisterProfilePrefsForMigration(prefs_.registry());
  }

 protected:
  TestingPrefServiceSimple prefs_;
};

TEST_F(CruxAdsObsoletePrefUtilTest, MigrateEnabledNotifications) {
  // Arrange
  prefs_.SetBoolean(kObsoleteOptedInToNotificationAds, true);

  // Act
  MigrateObsoleteProfilePrefs(&prefs_);

  // Assert
  EXPECT_TRUE(prefs_.GetBoolean(prefs::kNotificationsEnabled));
  EXPECT_FALSE(prefs_.HasPrefPath(kObsoleteOptedInToNotificationAds));
}

TEST_F(CruxAdsObsoletePrefUtilTest, MigrateDisabledNotifications) {
  // Arrange
  prefs_.SetBoolean(kObsoleteOptedInToNotificationAds, false);

  // Act
  MigrateObsoleteProfilePrefs(&prefs_);

  // Assert
  EXPECT_FALSE(prefs_.GetBoolean(prefs::kNotificationsEnabled));
  EXPECT_FALSE(prefs_.HasPrefPath(kObsoleteOptedInToNotificationAds));
}

TEST_F(CruxAdsObsoletePrefUtilTest,
       MigrateOverwritesExistingNotificationsEnabledPref) {
  // Arrange
  prefs_.SetBoolean(prefs::kNotificationsEnabled, false);
  prefs_.SetBoolean(kObsoleteOptedInToNotificationAds, true);

  // Act
  MigrateObsoleteProfilePrefs(&prefs_);

  // Assert
  EXPECT_TRUE(prefs_.GetBoolean(prefs::kNotificationsEnabled));
  EXPECT_FALSE(prefs_.HasPrefPath(kObsoleteOptedInToNotificationAds));
}

TEST_F(CruxAdsObsoletePrefUtilTest, MigrateUnsetNotificationsEnabledPref) {
  // Act
  MigrateObsoleteProfilePrefs(&prefs_);

  // Assert
  EXPECT_FALSE(prefs_.HasPrefPath(prefs::kNotificationsEnabled));
  EXPECT_FALSE(prefs_.GetBoolean(prefs::kNotificationsEnabled));
}

TEST_F(CruxAdsObsoletePrefUtilTest,
       PreserveEnabledNotificationsWhenMigratedMoreThanOnce) {
  // Arrange
  prefs_.SetBoolean(kObsoleteOptedInToNotificationAds, true);
  MigrateObsoleteProfilePrefs(&prefs_);

  // Act
  MigrateObsoleteProfilePrefs(&prefs_);

  // Assert
  EXPECT_TRUE(prefs_.GetBoolean(prefs::kNotificationsEnabled));
}

TEST_F(CruxAdsObsoletePrefUtilTest,
       PreserveDisabledNotificationsWhenMigratedMoreThanOnce) {
  // Arrange
  prefs_.SetBoolean(kObsoleteOptedInToNotificationAds, false);
  MigrateObsoleteProfilePrefs(&prefs_);

  // Act
  MigrateObsoleteProfilePrefs(&prefs_);

  // Assert
  EXPECT_FALSE(prefs_.GetBoolean(prefs::kNotificationsEnabled));
}

}  // namespace crux_ads
