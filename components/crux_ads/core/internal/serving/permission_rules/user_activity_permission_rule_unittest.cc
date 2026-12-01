/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/permission_rules/user_activity_permission_rule.h"

#include "base/test/scoped_feature_list.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"
#include "crux/components/crux_ads/core/internal/user_attention/user_activity/user_activity_feature.h"
#include "crux/components/crux_ads/core/internal/user_attention/user_activity/user_activity_manager.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsUserActivityPermissionRuleTest : public test::TestBase {
 protected:
  void SetUp() override {
    test::TestBase::SetUp();

    scoped_feature_list_.InitAndEnableFeatureWithParameters(
        kUserActivityFeature, {{"triggers", "0D=1.0;0E=1.0;08=1.0"},
                               {"time_window", "1h"},
                               {"threshold", "2.0"}});
  }

  base::test::ScopedFeatureList scoped_feature_list_;
};

TEST_F(CruxAdsUserActivityPermissionRuleTest,
       ShouldAllowIfUserActivityScoreIsEqualToTheThreshold) {
  // Arrange
  UserActivityManager::GetInstance().RecordEvent(
      UserActivityEventType::kOpenedNewTab);
  UserActivityManager::GetInstance().RecordEvent(
      UserActivityEventType::kClosedTab);

  // Act & Assert
  EXPECT_TRUE(HasUserActivityPermission());
}

TEST_F(CruxAdsUserActivityPermissionRuleTest,
       ShouldAllowIfUserHasNotJoinedCruxRewards) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
  EXPECT_TRUE(HasUserActivityPermission());
}

TEST_F(
    CruxAdsUserActivityPermissionRuleTest,
    ShouldAllowIfUserHasJoinedCruxRewardsAndNotConnectedWalletAndUserActivityScoreIsLessThanThreshold) {
  // Arrange
  test::DisconnectExternalCruxRewardsWallet();

  UserActivityManager::GetInstance().RecordEvent(
      UserActivityEventType::kOpenedNewTab);

  // Act & Assert
  EXPECT_TRUE(HasUserActivityPermission());
}

TEST_F(CruxAdsUserActivityPermissionRuleTest,
       ShouldAllowIfUserActivityScoreIsGreaterThanThreshold) {
  // Arrange
  UserActivityManager::GetInstance().RecordEvent(
      UserActivityEventType::kOpenedNewTab);
  UserActivityManager::GetInstance().RecordEvent(
      UserActivityEventType::kTabStartedPlayingMedia);
  UserActivityManager::GetInstance().RecordEvent(
      UserActivityEventType::kClosedTab);

  // Act & Assert
  EXPECT_TRUE(HasUserActivityPermission());
}

TEST_F(CruxAdsUserActivityPermissionRuleTest,
       ShouldNotAllowIfUserActivityScoreIsLessThanThreshold) {
  // Arrange
  UserActivityManager::GetInstance().RecordEvent(
      UserActivityEventType::kOpenedNewTab);

  // Act & Assert
  EXPECT_FALSE(HasUserActivityPermission());
}

}  // namespace crux_ads
