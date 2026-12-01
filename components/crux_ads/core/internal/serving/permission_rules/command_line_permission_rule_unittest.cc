/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/permission_rules/command_line_permission_rule.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/global_state/global_state.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsCommandLinePermissionRuleTest : public test::TestBase {};

TEST_F(CruxAdsCommandLinePermissionRuleTest,
       ShouldAllowIfDidNotOverrideCommandLineSwitchesForProduction) {
  // Arrange
  ASSERT_TRUE(GlobalState::HasInstance());

  GlobalState::GetInstance()->CommandLineSwitches().environment_type =
      mojom::EnvironmentType::kProduction;

  GlobalState::GetInstance()
      ->CommandLineSwitches()
      .did_override_from_command_line = false;

  // Act & Assert
  EXPECT_TRUE(HasCommandLinePermission());
}

TEST_F(CruxAdsCommandLinePermissionRuleTest,
       ShouldAllowIfDidNotOverrideCommandLineSwitchesForStaging) {
  // Arrange
  ASSERT_TRUE(GlobalState::HasInstance());

  GlobalState::GetInstance()->CommandLineSwitches().environment_type =
      mojom::EnvironmentType::kStaging;

  GlobalState::GetInstance()
      ->CommandLineSwitches()
      .did_override_from_command_line = false;

  // Act & Assert
  EXPECT_TRUE(HasCommandLinePermission());
}

TEST_F(CruxAdsCommandLinePermissionRuleTest,
       ShouldNotAllowIfDidOverrideCommandLineSwitchesForProduction) {
  // Arrange
  ASSERT_TRUE(GlobalState::HasInstance());

  GlobalState::GetInstance()->CommandLineSwitches().environment_type =
      mojom::EnvironmentType::kProduction;

  GlobalState::GetInstance()
      ->CommandLineSwitches()
      .did_override_from_command_line = true;

  // Act & Assert
  EXPECT_FALSE(HasCommandLinePermission());
}

TEST_F(CruxAdsCommandLinePermissionRuleTest,
       ShouldAllowIfDidOverrideCommandLineSwitchesForStaging) {
  // Arrange
  ASSERT_TRUE(GlobalState::HasInstance());

  GlobalState::GetInstance()->CommandLineSwitches().environment_type =
      mojom::EnvironmentType::kStaging;

  GlobalState::GetInstance()
      ->CommandLineSwitches()
      .did_override_from_command_line = true;

  // Act & Assert
  EXPECT_TRUE(HasCommandLinePermission());
}

}  // namespace crux_ads
