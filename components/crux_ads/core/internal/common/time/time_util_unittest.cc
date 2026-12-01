/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/time/time_util.h"

#include <string_view>

#include "crux/components/crux_ads/core/internal/common/test/scoped_timezone_for_testing.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/timezone_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

// Parameterized by timezone to verify that time utility functions return
// correct local-time values regardless of DST, hemisphere, or UTC offset.

class CruxAdsTimeUtilTest
    : public test::TestBase,
      public ::testing::WithParamInterface<std::string_view> {
 protected:
  const test::ScopedTimezoneForTesting scoped_timezone_{GetParam()};
};

INSTANTIATE_TEST_SUITE_P(CruxAdsTimezones,
                         CruxAdsTimeUtilTest,
                         test::kTimezones,
                         test::TimezoneTestParamName);

TEST_P(CruxAdsTimeUtilTest, MinutesElapsedSinceLocalMidnight) {
  // Arrange
  const base::Time time = test::TimeFromString("November 18 2020 12:34:56");

  // Act & Assert
  EXPECT_EQ((12 * base::Time::kMinutesPerHour) + 34,
            MinutesElapsedSinceLocalMidnight(time));
}

TEST_P(CruxAdsTimeUtilTest, MinutesElapsedSinceLocalMidnightAtMidnight) {
  // Arrange
  const base::Time time = test::TimeFromString("November 18 2020 00:00:00");

  // Act & Assert
  EXPECT_EQ(0, MinutesElapsedSinceLocalMidnight(time));
}

TEST_P(CruxAdsTimeUtilTest,
       MinutesElapsedSinceLocalMidnightOneMinuteBeforeMidnight) {
  // Arrange
  const base::Time time = test::TimeFromString("November 18 2020 23:59:59");

  // Act & Assert
  EXPECT_EQ(1439, MinutesElapsedSinceLocalMidnight(time));
}

TEST_P(CruxAdsTimeUtilTest,
       MinutesElapsedSinceLocalMidnightDuringDstSpringForward) {
  // Arrange: 01:30 in a daylight saving time spring-forward window (clocks jump
  // 01:00→03:00 in America/New_York on March 8 2020). `LocalExplode` normalises
  // the skipped hour, so the result must still be the truncated elapsed minutes
  // (90) with no rounding artifacts.
  const base::Time time = test::TimeFromString("March 8 2020 01:30:00");

  // Act & Assert
  EXPECT_EQ(90, MinutesElapsedSinceLocalMidnight(time));
}

TEST_P(CruxAdsTimeUtilTest, LocalTimeAtBeginningOfPreviousMonth) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("November 18 2020 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("October 1 2020 00:00:00.000"),
            LocalTimeAtBeginningOfPreviousMonth());
}

TEST_P(CruxAdsTimeUtilTest, LocalTimeAtBeginningOfPreviousMonthOnTheCusp) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("January 1 2020 00:00:00.000"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("December 1 2019 00:00:00.000"),
            LocalTimeAtBeginningOfPreviousMonth());
}

TEST_P(CruxAdsTimeUtilTest, LocalTimeAtEndOfPreviousMonth) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("November 18 2020 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("October 31 2020 23:59:59.999"),
            LocalTimeAtEndOfPreviousMonth());
}

TEST_P(CruxAdsTimeUtilTest, LocalTimeAtEndOfPreviousMonthOnTheCusp) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("January 1 2020 00:00:00.000"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("December 31 2019 23:59:59.999"),
            LocalTimeAtEndOfPreviousMonth());
}

TEST_P(CruxAdsTimeUtilTest, LocalTimeAtBeginningOfThisMonth) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("November 18 2020 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("November 1 2020 00:00:00.000"),
            LocalTimeAtBeginningOfThisMonth());
}

TEST_P(CruxAdsTimeUtilTest, LocalTimeAtEndOfThisMonth) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("November 18 2020 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("November 30 2020 23:59:59.999"),
            LocalTimeAtEndOfThisMonth());
}

TEST_P(CruxAdsTimeUtilTest,
       LocalTimeAtBeginningOfPreviousMonthDuringDstInNewYorkAndStdInAuckland) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("July 18 2020 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("June 1 2020 00:00:00.000"),
            LocalTimeAtBeginningOfPreviousMonth());
}

TEST_P(CruxAdsTimeUtilTest,
       LocalTimeAtEndOfPreviousMonthDuringDstInNewYorkAndStdInAuckland) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("July 18 2020 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("June 30 2020 23:59:59.999"),
            LocalTimeAtEndOfPreviousMonth());
}

TEST_P(CruxAdsTimeUtilTest, LocalTimeAtEndOfThisMonthDuringCommonYear) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("February 18 2019 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("February 28 2019 23:59:59.999"),
            LocalTimeAtEndOfThisMonth());
}

TEST_P(CruxAdsTimeUtilTest, LocalTimeAtEndOfPreviousMonthDuringCommonYear) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("March 18 2019 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("February 28 2019 23:59:59.999"),
            LocalTimeAtEndOfPreviousMonth());
}

TEST_P(CruxAdsTimeUtilTest, LocalTimeAtEndOfThisMonthDuringLeapYear) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("February 18 2020 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("February 29 2020 23:59:59.999"),
            LocalTimeAtEndOfThisMonth());
}

TEST_P(CruxAdsTimeUtilTest, LocalTimeAtEndOfPreviousMonthDuringLeapYear) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("March 18 2020 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("February 29 2020 23:59:59.999"),
            LocalTimeAtEndOfPreviousMonth());
}

TEST_P(CruxAdsTimeUtilTest,
       LocalTimeAtBeginningOfThisMonthDuringDstInNewYorkAndStdInAuckland) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("July 18 2020 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("July 1 2020 00:00:00.000"),
            LocalTimeAtBeginningOfThisMonth());
}

TEST_P(CruxAdsTimeUtilTest,
       LocalTimeAtEndOfThisMonthDuringDstInNewYorkAndStdInAuckland) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("July 18 2020 12:34:56.789"));

  // Act & Assert
  EXPECT_EQ(test::TimeFromString("July 31 2020 23:59:59.999"),
            LocalTimeAtEndOfThisMonth());
}

}  // namespace crux_ads
