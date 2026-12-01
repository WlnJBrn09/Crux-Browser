/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/permission_rules/full_screen_mode_permission_rule.h"

#include "base/test/scoped_feature_list.h"
#include "crux/components/crux_ads/core/internal/common/operating_system/operating_system_types.h"
#include "crux/components/crux_ads/core/internal/common/test/mock_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/serving/permission_rules/permission_rule_feature.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsFullScreenModePermissionRuleTest : public test::TestBase {};

TEST_F(CruxAdsFullScreenModePermissionRuleTest, ShouldAllow) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      kPermissionRulesFeature);

  EXPECT_TRUE(HasFullScreenModePermission());
}

TEST_F(CruxAdsFullScreenModePermissionRuleTest, ShouldAlwaysAllowOnAndroid) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      kPermissionRulesFeature);

  fake_operating_system_.SetType(OperatingSystemType::kAndroid);

  test::MockIsBrowserInFullScreenMode(ads_client_mock_, true);

  // Act & Assert
  EXPECT_TRUE(HasFullScreenModePermission());
}

TEST_F(CruxAdsFullScreenModePermissionRuleTest, ShouldAlwaysAllowOnIOS) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      kPermissionRulesFeature);

  fake_operating_system_.SetType(OperatingSystemType::kIOS);

  test::MockIsBrowserInFullScreenMode(ads_client_mock_, true);

  // Act & Assert
  EXPECT_TRUE(HasFullScreenModePermission());
}

TEST_F(CruxAdsFullScreenModePermissionRuleTest, ShouldNotAllow) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      kPermissionRulesFeature);

  test::MockIsBrowserInFullScreenMode(ads_client_mock_, true);

  // Act & Assert
  EXPECT_FALSE(HasFullScreenModePermission());
}

TEST_F(CruxAdsFullScreenModePermissionRuleTest,
       ShouldAllowIfPermissionRuleIsDisabled) {
  // Arrange
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeatureWithParameters(
      kPermissionRulesFeature,
      {{"should_only_serve_ads_in_windowed_mode", "false"}});

  test::MockIsBrowserInFullScreenMode(ads_client_mock_, true);

  // Act & Assert
  EXPECT_TRUE(HasFullScreenModePermission());
}

}  // namespace crux_ads
