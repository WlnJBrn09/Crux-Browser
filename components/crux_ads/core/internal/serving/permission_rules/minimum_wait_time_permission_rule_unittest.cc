/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/permission_rules/minimum_wait_time_permission_rule.h"

#include <vector>

#include "base/time/time.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsMinimumWaitTimePermissionRuleTest : public test::TestBase {};

TEST_F(CruxAdsMinimumWaitTimePermissionRuleTest, ShouldAllowIfNoHistory) {
  // Arrange
  const std::vector<base::Time> history;

  // Act & Assert
  EXPECT_TRUE(HasMinimumWaitTimePermission(
      history, /*time_constraint=*/base::Minutes(1)));
}

TEST_F(CruxAdsMinimumWaitTimePermissionRuleTest,
       ShouldAllowIfDoesNotExceedCap) {
  // Arrange
  const std::vector<base::Time> history = {test::Now()};

  AdvanceClockBy(base::Minutes(1));

  // Act & Assert
  EXPECT_TRUE(HasMinimumWaitTimePermission(
      history, /*time_constraint=*/base::Minutes(1)));
}

TEST_F(CruxAdsMinimumWaitTimePermissionRuleTest, ShouldNotAllowIfExceedsCap) {
  // Arrange
  const std::vector<base::Time> history = {test::Now()};

  AdvanceClockBy(base::Minutes(1) - base::Milliseconds(1));

  // Act & Assert
  EXPECT_FALSE(HasMinimumWaitTimePermission(
      history, /*time_constraint=*/base::Minutes(1)));
}

}  // namespace crux_ads
