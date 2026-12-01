/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/time/time_constraint_util.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsTimeConstraintUtilTest : public test::TestBase {};

TEST_F(CruxAdsTimeConstraintUtilTest, DoesRespectIfNoHistory) {
  // Arrange
  const std::vector<base::Time> history;

  // Act & Assert
  EXPECT_TRUE(DoesHistoryRespectRollingTimeConstraint(
      history, /*time_constraint=*/base::Days(1), /*cap=*/1));
}

TEST_F(CruxAdsTimeConstraintUtilTest, DoNotRespectTimeConstraintIfCapIsZero) {
  // Arrange
  const std::vector<base::Time> history;

  // Act & Assert
  EXPECT_TRUE(DoesHistoryRespectRollingTimeConstraint(
      history, /*time_constraint=*/base::Days(1), /*cap=*/0));
}

TEST_F(CruxAdsTimeConstraintUtilTest,
       DoesRespectTimeConstraintIfNotExceededCap) {
  // Arrange
  std::vector<base::Time> history;
  history.push_back(test::Now());

  // Act & Assert
  EXPECT_TRUE(DoesHistoryRespectRollingTimeConstraint(
      history, /*time_constraint=*/base::Days(1), /*cap=*/2));
}

TEST_F(CruxAdsTimeConstraintUtilTest,
       DoesNotRespectTimeConstraintIfExceededCap) {
  // Arrange
  std::vector<base::Time> history;
  history.push_back(test::Now());
  history.push_back(test::Now());

  // Act & Assert
  EXPECT_FALSE(DoesHistoryRespectRollingTimeConstraint(
      history, /*time_constraint=*/base::Days(1), /*cap=*/2));
}

TEST_F(CruxAdsTimeConstraintUtilTest,
       DoesRespectTimeConstraintIfTimeConstraintHasPassed) {
  // Arrange
  std::vector<base::Time> history;
  history.push_back(test::Now());

  AdvanceClockBy(base::Days(1));

  // Act & Assert
  EXPECT_TRUE(DoesHistoryRespectRollingTimeConstraint(
      history, /*time_constraint=*/base::Days(1), /*cap=*/1));
}

TEST_F(CruxAdsTimeConstraintUtilTest,
       DoesRespectTimeConstraintOnCuspIfNotExceededCap) {
  // Arrange
  std::vector<base::Time> history;
  history.push_back(test::Now());

  AdvanceClockBy(base::Days(1) - base::Milliseconds(1));

  // Act & Assert
  EXPECT_TRUE(DoesHistoryRespectRollingTimeConstraint(
      history, /*time_constraint=*/base::Days(1), /*cap=*/2));
}

TEST_F(CruxAdsTimeConstraintUtilTest,
       DoesNotRespectTimeConstraintOnCuspIfExceededCap) {
  // Arrange
  std::vector<base::Time> history;
  history.push_back(test::Now());

  AdvanceClockBy(base::Days(1) - base::Milliseconds(1));

  // Act & Assert
  EXPECT_FALSE(DoesHistoryRespectRollingTimeConstraint(
      history, /*time_constraint=*/base::Days(1), /*cap=*/1));
}

TEST_F(
    CruxAdsTimeConstraintUtilTest,
    DoesRespectTimeConstraintIfHistorySizeIsHigherThanRemainingCapAndTimeConstraintHasPassed) {
  // Arrange
  std::vector<base::Time> history;
  history.push_back(test::Now());
  history.push_back(test::Now());

  AdvanceClockBy(base::Days(1));

  // Act & Assert
  EXPECT_TRUE(DoesHistoryRespectRollingTimeConstraint(
      history, /*time_constraint=*/base::Days(1), /*cap=*/1));
}

TEST_F(CruxAdsTimeConstraintUtilTest,
       DoesNotRespectTimeConstraintIfHistorySizeIsHigherThanRemainingCap) {
  // Arrange
  std::vector<base::Time> history;
  history.push_back(test::Now());
  history.push_back(test::Now());

  // Act & Assert
  EXPECT_FALSE(DoesHistoryRespectRollingTimeConstraint(
      history, /*time_constraint=*/base::Days(1), /*cap=*/1));
}

}  // namespace crux_ads
