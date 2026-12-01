/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/targeting/condition_matcher/matchers/numerical_operator_condition_matcher_util.h"

#include "base/values.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsNumericalOperatorConditionMatcherUtilTest
    : public test::TestBase {};

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       GetNumericalOperatorType) {
  // Act & Assert
  EXPECT_EQ(ConditionMatcherOperatorType::kEqual,
            MaybeParseNumericalOperatorType("[R=]:1"));
  EXPECT_EQ(ConditionMatcherOperatorType::kNotEqual,
            MaybeParseNumericalOperatorType("[R≠]:1"));
  EXPECT_EQ(ConditionMatcherOperatorType::kGreaterThan,
            MaybeParseNumericalOperatorType("[R>]:1"));
  EXPECT_EQ(ConditionMatcherOperatorType::kGreaterThanOrEqual,
            MaybeParseNumericalOperatorType("[R≥]:1"));
  EXPECT_EQ(ConditionMatcherOperatorType::kLessThan,
            MaybeParseNumericalOperatorType("[R<]:1"));
  EXPECT_EQ(ConditionMatcherOperatorType::kLessThanOrEqual,
            MaybeParseNumericalOperatorType("[R≤]:1"));
  EXPECT_EQ(ConditionMatcherOperatorType::kGreaterThan,
            MaybeParseNumericalOperatorType("[R>]:some.pref.path"));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotGetNumericalOperatorTypeForNonOperator) {
  // Act & Assert
  EXPECT_FALSE(MaybeParseNumericalOperatorType("[T=]:1"));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotGetNumericalOperatorTypeForEmptyCondition) {
  // Act & Assert
  EXPECT_FALSE(MaybeParseNumericalOperatorType(""));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       ResolveNumericalOperandForLiteralInteger) {
  // Act
  const auto numerical_operand =
      MaybeResolveNumericalOperand("[R=]:42", /*virtual_prefs=*/{});
  ASSERT_TRUE(numerical_operand);

  // Assert
  EXPECT_DOUBLE_EQ(42.0, *numerical_operand);
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       ResolveNumericalOperandForLiteralFloat) {
  // Act
  const auto numerical_operand =
      MaybeResolveNumericalOperand("[R=]:3.14", /*virtual_prefs=*/{});
  ASSERT_TRUE(numerical_operand);

  // Assert
  EXPECT_DOUBLE_EQ(3.14, *numerical_operand);
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       ResolveNumericalOperandForPrefPath) {
  // Act
  const auto numerical_operand = MaybeResolveNumericalOperand(
      "[R>]:[virtual]:foo",
      /*virtual_prefs=*/base::DictValue().Set("[virtual]:foo", 7.0));
  ASSERT_TRUE(numerical_operand);

  // Assert
  EXPECT_DOUBLE_EQ(7.0, *numerical_operand);
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotResolveNumericalOperandForEmptyCondition) {
  // Act & Assert
  EXPECT_FALSE(MaybeResolveNumericalOperand("", /*virtual_prefs=*/{}));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotResolveNumericalOperandForMissingColonInCondition) {
  // Act & Assert
  EXPECT_FALSE(MaybeResolveNumericalOperand("[R=]", /*virtual_prefs=*/{}));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotResolveNumericalOperandForEmptyOperandInCondition) {
  // Act & Assert
  EXPECT_FALSE(MaybeResolveNumericalOperand("[R=]:", /*virtual_prefs=*/{}));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotResolveNumericalOperandForMalformedInput) {
  // Act & Assert
  EXPECT_FALSE(MaybeResolveNumericalOperand("[R=]: 1 ", /*virtual_prefs=*/{}));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotResolveNumericalOperandForUnknownPrefPath) {
  // Act & Assert
  EXPECT_FALSE(MaybeResolveNumericalOperand("[R=]:[virtual]:missing",
                                            /*virtual_prefs=*/{}));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotResolveNumericalOperandForNonNumericPrefPath) {
  // Act & Assert
  EXPECT_FALSE(
      MaybeResolveNumericalOperand("[R=]:[virtual]:foo",
                                   /*virtual_prefs=*/base::DictValue().Set(
                                       "[virtual]:foo", "not_a_number")));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotMatchNumericalOperatorForEmptyValue) {
  // Act & Assert
  EXPECT_EQ(
      ConditionMatchResult::kInvalid,
      MatchNumericalOperator("", ConditionMatcherOperatorType::kEqual, 0));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest, MatchEqualOperator) {
  // Act & Assert
  EXPECT_EQ(
      ConditionMatchResult::kMatch,
      MatchNumericalOperator("1.0", ConditionMatcherOperatorType::kEqual, 1));
  EXPECT_EQ(
      ConditionMatchResult::kMatch,
      MatchNumericalOperator("1", ConditionMatcherOperatorType::kEqual, 1));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotMatchEqualOperator) {
  // Act & Assert
  EXPECT_EQ(
      ConditionMatchResult::kNoMatch,
      MatchNumericalOperator("1.0", ConditionMatcherOperatorType::kEqual, 2));
  EXPECT_EQ(
      ConditionMatchResult::kNoMatch,
      MatchNumericalOperator("1", ConditionMatcherOperatorType::kEqual, 2));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       MatchNotEqualOperator) {
  // Act & Assert
  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator("1.0",
                                   ConditionMatcherOperatorType::kNotEqual, 2));
  EXPECT_EQ(
      ConditionMatchResult::kMatch,
      MatchNumericalOperator("1", ConditionMatcherOperatorType::kNotEqual, 2));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotMatchNotEqualOperator) {
  // Act & Assert
  EXPECT_EQ(ConditionMatchResult::kNoMatch,
            MatchNumericalOperator("1.0",
                                   ConditionMatcherOperatorType::kNotEqual, 1));
  EXPECT_EQ(
      ConditionMatchResult::kNoMatch,
      MatchNumericalOperator("1", ConditionMatcherOperatorType::kNotEqual, 1));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       MatchGreaterThanOperator) {
  // Act & Assert
  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator(
                "1.0", ConditionMatcherOperatorType::kGreaterThan, 0));
  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator(
                "1", ConditionMatcherOperatorType::kGreaterThan, 0));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotMatchGreaterThanOperator) {
  // Act & Assert
  EXPECT_EQ(ConditionMatchResult::kNoMatch,
            MatchNumericalOperator(
                "1.0", ConditionMatcherOperatorType::kGreaterThan, 1));
  EXPECT_EQ(ConditionMatchResult::kNoMatch,
            MatchNumericalOperator(
                "1", ConditionMatcherOperatorType::kGreaterThan, 1));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       MatchGreaterThanOrEqualOperator) {
  // Act & Assert
  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator(
                "1.0", ConditionMatcherOperatorType::kGreaterThanOrEqual, 0));
  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator(
                "1", ConditionMatcherOperatorType::kGreaterThanOrEqual, 0));

  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator(
                "1.0", ConditionMatcherOperatorType::kGreaterThanOrEqual, 1));
  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator(
                "1", ConditionMatcherOperatorType::kGreaterThanOrEqual, 1));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotMatchGreaterThanOrEqualOperator) {
  // Act & Assert
  EXPECT_EQ(ConditionMatchResult::kNoMatch,
            MatchNumericalOperator(
                "1.0", ConditionMatcherOperatorType::kGreaterThanOrEqual, 2));
  EXPECT_EQ(ConditionMatchResult::kNoMatch,
            MatchNumericalOperator(
                "1", ConditionMatcherOperatorType::kGreaterThanOrEqual, 2));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       MatchLessThanOperator) {
  // Act & Assert
  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator("1.0",
                                   ConditionMatcherOperatorType::kLessThan, 2));
  EXPECT_EQ(
      ConditionMatchResult::kMatch,
      MatchNumericalOperator("1", ConditionMatcherOperatorType::kLessThan, 2));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotMatchLessThanOperator) {
  // Act & Assert
  EXPECT_EQ(ConditionMatchResult::kNoMatch,
            MatchNumericalOperator("1.0",
                                   ConditionMatcherOperatorType::kLessThan, 1));
  EXPECT_EQ(
      ConditionMatchResult::kNoMatch,
      MatchNumericalOperator("1", ConditionMatcherOperatorType::kLessThan, 1));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       MatchLessThanOrEqualOperator) {
  // Act & Assert
  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator(
                "1.0", ConditionMatcherOperatorType::kLessThanOrEqual, 1));
  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator(
                "1", ConditionMatcherOperatorType::kLessThanOrEqual, 1));

  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator(
                "1.0", ConditionMatcherOperatorType::kLessThanOrEqual, 2));
  EXPECT_EQ(ConditionMatchResult::kMatch,
            MatchNumericalOperator(
                "1", ConditionMatcherOperatorType::kLessThanOrEqual, 2));
}

TEST_F(CruxAdsNumericalOperatorConditionMatcherUtilTest,
       DoNotMatchLessThanOrEqualOperator) {
  // Act & Assert
  EXPECT_EQ(ConditionMatchResult::kNoMatch,
            MatchNumericalOperator(
                "1.0", ConditionMatcherOperatorType::kLessThanOrEqual, 0));
  EXPECT_EQ(ConditionMatchResult::kNoMatch,
            MatchNumericalOperator(
                "1", ConditionMatcherOperatorType::kLessThanOrEqual, 0));
}

}  // namespace crux_ads
