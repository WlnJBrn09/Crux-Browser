/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/operating_system/operating_system.h"

#include "crux/components/crux_ads/core/internal/common/operating_system/operating_system_types.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsOperatingSystemTest : public test::TestBase {};

TEST_F(CruxAdsOperatingSystemTest, GetNameForAndroid) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kAndroid);

  // Act & Assert
  EXPECT_EQ("android", OperatingSystem::GetInstance().GetName());
}

TEST_F(CruxAdsOperatingSystemTest, GetNameForIOS) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kIOS);

  // Act & Assert
  EXPECT_EQ("ios", OperatingSystem::GetInstance().GetName());
}

TEST_F(CruxAdsOperatingSystemTest, GetNameForLinux) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kLinux);

  // Act & Assert
  EXPECT_EQ("linux", OperatingSystem::GetInstance().GetName());
}

TEST_F(CruxAdsOperatingSystemTest, GetNameForMacOS) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kMacOS);

  // Act & Assert
  EXPECT_EQ("macos", OperatingSystem::GetInstance().GetName());
}

TEST_F(CruxAdsOperatingSystemTest, GetNameForWindows) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kWindows);

  // Act & Assert
  EXPECT_EQ("windows", OperatingSystem::GetInstance().GetName());
}

TEST_F(CruxAdsOperatingSystemTest, GetTypeForAndroid) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kAndroid);

  // Act & Assert
  EXPECT_EQ(OperatingSystemType::kAndroid,
            OperatingSystem::GetInstance().GetType());
}

TEST_F(CruxAdsOperatingSystemTest, GetTypeForIOS) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kIOS);

  // Act & Assert
  EXPECT_EQ(OperatingSystemType::kIOS,
            OperatingSystem::GetInstance().GetType());
}

TEST_F(CruxAdsOperatingSystemTest, GetTypeForLinux) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kLinux);

  // Act & Assert
  EXPECT_EQ(OperatingSystemType::kLinux,
            OperatingSystem::GetInstance().GetType());
}

TEST_F(CruxAdsOperatingSystemTest, GetTypeForMacOS) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kMacOS);

  // Act & Assert
  EXPECT_EQ(OperatingSystemType::kMacOS,
            OperatingSystem::GetInstance().GetType());
}

TEST_F(CruxAdsOperatingSystemTest, GetTypeForWindows) {
  // Arrange
  fake_operating_system_.SetType(OperatingSystemType::kWindows);

  // Act & Assert
  EXPECT_EQ(OperatingSystemType::kWindows,
            OperatingSystem::GetInstance().GetType());
}

}  // namespace crux_ads
