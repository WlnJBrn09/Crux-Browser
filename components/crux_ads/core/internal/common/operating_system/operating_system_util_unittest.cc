/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/operating_system/operating_system_util.h"

#include "crux/components/crux_ads/core/internal/common/operating_system/operating_system.h"
#include "crux/components/crux_ads/core/internal/common/operating_system/operating_system_types.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsOperatingSystemUtilTest : public test::TestBase {};

TEST_F(CruxAdsOperatingSystemUtilTest, IsMobileOnAndroid) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kAndroid);
  OperatingSystem::SetForTesting(&fake_operating_system_);

  // Act & Assert
  EXPECT_TRUE(IsMobile());
}

TEST_F(CruxAdsOperatingSystemUtilTest, IsMobileOnIOS) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kIOS);
  OperatingSystem::SetForTesting(&fake_operating_system_);

  // Act & Assert
  EXPECT_TRUE(IsMobile());
}

TEST_F(CruxAdsOperatingSystemUtilTest, IsNotMobileOnLinux) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kLinux);
  OperatingSystem::SetForTesting(&fake_operating_system_);

  // Act & Assert
  EXPECT_FALSE(IsMobile());
}

TEST_F(CruxAdsOperatingSystemUtilTest, IsNotMobileOnMacOS) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kMacOS);
  OperatingSystem::SetForTesting(&fake_operating_system_);

  // Act & Assert
  EXPECT_FALSE(IsMobile());
}

TEST_F(CruxAdsOperatingSystemUtilTest, IsNotMobileOnWindows) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kWindows);
  OperatingSystem::SetForTesting(&fake_operating_system_);

  // Act & Assert
  EXPECT_FALSE(IsMobile());
}

}  // namespace crux_ads
