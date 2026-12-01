/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/ad_units/notification_ad/notification_ad_handler_util.h"

#include "crux/components/crux_ads/core/internal/common/operating_system/operating_system.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsNotificationAdUtilTest : public test::TestBase {};

TEST_F(CruxAdsNotificationAdUtilTest, CanServeIfUserIsActive) {
  // Act & Assert
  EXPECT_TRUE(CanServeIfUserIsActive());
}

TEST_F(CruxAdsNotificationAdUtilTest, CannotServeIfUserIsActive) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kAndroid);
  OperatingSystem::SetForTesting(&fake_operating_system_);

  // Act & Assert
  EXPECT_FALSE(CanServeIfUserIsActive());
}

TEST_F(CruxAdsNotificationAdUtilTest, ShouldServe) {
  // Act & Assert
  EXPECT_TRUE(ShouldServe());
}

TEST_F(CruxAdsNotificationAdUtilTest,
       ShouldNotServeIfNotificationAdsAreDisabled) {
  // Arrange
  test::DisableNotificationAds();

  // Act & Assert
  EXPECT_FALSE(ShouldServe());
}

TEST_F(CruxAdsNotificationAdUtilTest, CanServeAtRegularIntervals) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kAndroid);
  OperatingSystem::SetForTesting(&fake_operating_system_);

  // Act & Assert
  EXPECT_TRUE(CanServeAtRegularIntervals());
}

TEST_F(CruxAdsNotificationAdUtilTest, CannotServeAtRegularIntervals) {
  // Act & Assert
  EXPECT_FALSE(CanServeAtRegularIntervals());
}

}  // namespace crux_ads
