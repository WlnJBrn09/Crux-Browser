/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/settings/settings.h"

#include "base/test/scoped_feature_list.h"
#include "crux/components/crux_ads/core/internal/common/test/profile_pref_value_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"
#include "crux/components/crux_ads/core/public/ad_units/notification_ad/notification_ad_feature.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsSettingsTest : public test::TestBase {};

TEST_F(CruxAdsSettingsTest, UserHasJoinedCruxRewards) {
  // Act & Assert
  EXPECT_TRUE(UserHasJoinedCruxRewards());
}

TEST_F(CruxAdsSettingsTest, UserHasNotJoinedCruxRewards) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
  EXPECT_FALSE(UserHasJoinedCruxRewards());
}

TEST_F(CruxAdsSettingsTest, UserHasJoinedCruxRewardsAndConnectedWallet) {
  // Act & Assert
  EXPECT_TRUE(UserHasJoinedCruxRewardsAndConnectedWallet());
  EXPECT_FALSE(UserHasJoinedCruxRewardsAndNotConnectedWallet());
}

TEST_F(CruxAdsSettingsTest, UserHasJoinedCruxRewardsAndNotConnectedWallet) {
  // Arrange
  test::DisconnectExternalCruxRewardsWallet();

  // Act & Assert
  EXPECT_FALSE(UserHasJoinedCruxRewardsAndConnectedWallet());
  EXPECT_TRUE(UserHasJoinedCruxRewardsAndNotConnectedWallet());
}

TEST_F(CruxAdsSettingsTest, NewTabPageAdsAreEnabledByDefault) {
  // Act & Assert
  EXPECT_TRUE(IsNewTabPageAdsEnabled());
}

TEST_F(CruxAdsSettingsTest,
       NewTabPageAdsAreDisabledWhenBackgroundImagesAreDisabled) {
  // Arrange
  test::DisableNewTabPageBackgroundImages();

  // Act & Assert
  EXPECT_FALSE(IsNewTabPageAdsEnabled());
}

TEST_F(CruxAdsSettingsTest,
       NewTabPageAdsAreDisabledWhenSponsoredAdsAreDisabled) {
  // Arrange
  test::DisableSponsoredAds();

  // Act & Assert
  EXPECT_FALSE(IsNewTabPageAdsEnabled());
}

TEST_F(CruxAdsSettingsTest, SponsoredAdsAreEnabledByDefault) {
  // Act & Assert
  EXPECT_TRUE(IsSponsoredAdsEnabled());
}

TEST_F(CruxAdsSettingsTest, SponsoredAdsAreDisabled) {
  // Arrange
  test::DisableSponsoredAds();

  // Act & Assert
  EXPECT_FALSE(IsSponsoredAdsEnabled());
}

TEST_F(CruxAdsSettingsTest, NotificationAdsAreEnabled) {
  // Act & Assert
  EXPECT_TRUE(IsNotificationAdsEnabled());
}

TEST_F(CruxAdsSettingsTest, NotificationAdsAreDisabled) {
  // Arrange
  test::DisableNotificationAds();

  // Act & Assert
  EXPECT_FALSE(IsNotificationAdsEnabled());
}

TEST_F(CruxAdsSettingsTest, MaximumNotificationAdsPerHour) {
  // Arrange
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeatureWithParameters(
      kNotificationAdFeature, {{"default_ads_per_hour", "2"}});

  test::SetProfileInt64PrefValue(prefs::kMaximumNotificationAdsPerHour, 3);

  // Act & Assert
  EXPECT_EQ(3, GetMaximumNotificationAdsPerHour());
}

TEST_F(CruxAdsSettingsTest, DefaultMaximumNotificationAdsPerHour) {
  // Arrange
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeatureWithParameters(
      kNotificationAdFeature, {{"default_ads_per_hour", "2"}});

  // Act & Assert
  EXPECT_EQ(2, GetMaximumNotificationAdsPerHour());
}

}  // namespace crux_ads
