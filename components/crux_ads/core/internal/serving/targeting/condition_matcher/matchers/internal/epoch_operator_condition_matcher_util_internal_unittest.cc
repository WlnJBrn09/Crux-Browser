/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/targeting/condition_matcher/matchers/internal/epoch_operator_condition_matcher_util_internal.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsOperatorConditionMatcherUtilInternalTest : public test::TestBase {
};

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       DoNotParseNegativeDays) {
  // Act & Assert
  EXPECT_FALSE(MaybeParseDays("[T=]:-1"));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest, ParseDayZero) {
  // Act & Assert
  EXPECT_EQ(0, MaybeParseDays("[T=]:0"));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest, MaybeParseDays) {
  // Act & Assert
  EXPECT_EQ(7, MaybeParseDays("[T=]:7"));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       DoNotParseNonIntegerDays) {
  // Act & Assert
  EXPECT_FALSE(MaybeParseDays("[T=]:1.5"));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       DoNotParseMalformedDays) {
  // Act & Assert
  EXPECT_FALSE(MaybeParseDays("[T=]: 7 "));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       DoNotParseInvalidDays) {
  // Act & Assert
  EXPECT_FALSE(MaybeParseDays("[T=]:seven"));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest, IsUnixEpochTimestamp) {
  // Act & Assert
  EXPECT_TRUE(IsUnixEpochTimestamp(0));
  EXPECT_TRUE(IsUnixEpochTimestamp(2147483647));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       IsNotUnixEpochTimestamp) {
  // Act & Assert
  EXPECT_FALSE(IsUnixEpochTimestamp(-1));
  EXPECT_FALSE(IsUnixEpochTimestamp(2147483648));
  EXPECT_FALSE(IsUnixEpochTimestamp(
      13372214400000000 /* 1st October 2024 00:00:00 UTC */));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest, WindowsToUnixEpoch) {
  // Arrange
  AdvanceClockTo(test::TimeFromUTCString("3 October 2024"));

  // Act & Assert
  EXPECT_EQ(1727740800,
            WindowsToUnixEpoch(
                13372214400000000 /* 1st October 2024 00:00:00 UTC */));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       TimeDeltaSinceUnixEpoch) {
  // Arrange
  AdvanceClockTo(test::TimeFromUTCString("3 October 2024"));

  // Act & Assert
  EXPECT_EQ(base::Days(2),
            TimeDeltaSinceEpoch(1727740800 /*1st October 2024 00:00:00 UTC*/));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       TimeDeltaSinceWindowsEpoch) {
  // Arrange
  AdvanceClockTo(test::TimeFromUTCString("3 October 2024"));

  // Act & Assert
  EXPECT_EQ(base::Days(2),
            TimeDeltaSinceEpoch(
                13372214400000000 /*1st October 2024 00:00:00.000 UTC*/));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       ParseWindowsEpochTimeDelta) {
  // Arrange
  AdvanceClockTo(test::TimeFromUTCString("3 October 2024"));

  // Act & Assert
  EXPECT_EQ(base::Days(2),
            MaybeParseTimeDelta(
                "13372214400000000" /*1st October 2024 00:00:00 UTC*/));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       ParseUnixEpochWithFractionalSecondsTimeDelta) {
  // Arrange
  AdvanceClockTo(test::TimeFromUTCString("3 October 2024"));

  // Act & Assert
  EXPECT_EQ(base::Days(2),
            MaybeParseTimeDelta(
                "1727740800.3237710" /*1st October 2024 00:00:00 UTC*/));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       ParseUnixEpochTimeDelta) {
  // Arrange
  AdvanceClockTo(test::TimeFromUTCString("3 October 2024"));

  // Act & Assert
  EXPECT_EQ(base::Days(2), MaybeParseTimeDelta(
                               "1727740800" /*1st October 2024 00:00:00 UTC*/));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       ParseTimeStringTimeDelta) {
  // Arrange
  AdvanceClockTo(test::TimeFromUTCString("3 October 2024"));

  // Act & Assert
  EXPECT_EQ(base::Days(2),
            MaybeParseTimeDelta(
                "2024-10-01T00:00:00Z" /*1st October 2024 00:00:00 UTC*/));
  EXPECT_EQ(
      base::Days(2),
      MaybeParseTimeDelta(
          "2024-10-01T00:00:00.000000Z" /*1st October 2024 00:00:00 UTC*/));
  EXPECT_EQ(base::Days(2),
            MaybeParseTimeDelta(
                "2024-10-01T00:00:00" /*1st October 2024 00:00:00 UTC*/));
  EXPECT_EQ(
      base::Days(2),
      MaybeParseTimeDelta(
          "2024-10-01T00:00:00.000000" /*1st October 2024 00:00:00 UTC*/));
  EXPECT_EQ(base::Days(2),
            MaybeParseTimeDelta(
                "2024-09-30T19:00:00-05:00" /*1st October 2024 00:00:00 UTC*/));
  EXPECT_EQ(base::Days(2),
            MaybeParseTimeDelta(
                "1 Oct 2024 00:00:00" /*1st October 2024 00:00:00 UTC*/));
  EXPECT_EQ(
      base::Days(2),
      MaybeParseTimeDelta(
          "1 Oct 2024 00:00:00.000000" /*1st October 2024 00:00:00 UTC*/));
  EXPECT_EQ(base::Days(2),
            MaybeParseTimeDelta(
                "30 Sept 2024 19:00:00 EST" /*1st October 2024 00:00:00 UTC*/));
}

TEST_F(CruxAdsOperatorConditionMatcherUtilInternalTest,
       DoNotMaybeParseTimeDelta) {
  // Act & Assert
  EXPECT_FALSE(MaybeParseTimeDelta("broken time"));
}

}  // namespace crux_ads
