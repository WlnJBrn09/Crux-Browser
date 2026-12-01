/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/targeting/condition_matcher/prefs/internal/condition_matcher_keyword_path_component_util.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "testing/gmock/include/gmock/gmock.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConditionMatcherKeywordPathComponentUtilTest
    : public test::TestBase {};

TEST_F(CruxAdsConditionMatcherKeywordPathComponentUtilTest,
       ParseValueForExactKeyword) {
  // Act & Assert
  EXPECT_THAT(MaybeParseKeywordPathComponentValue("keyword", "keyword"),
              ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsConditionMatcherKeywordPathComponentUtilTest,
       ParseValueForKeywordWithEmptyValue) {
  // Act & Assert
  EXPECT_THAT(MaybeParseKeywordPathComponentValue("keyword=", "keyword"),
              ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsConditionMatcherKeywordPathComponentUtilTest,
       ParseValueForKeywordWithValue) {
  // Act & Assert
  EXPECT_EQ("value",
            MaybeParseKeywordPathComponentValue("keyword=value", "keyword"));
}

TEST_F(CruxAdsConditionMatcherKeywordPathComponentUtilTest,
       DoNotParseValueWhenKeywordHasNoSeparator) {
  // Act & Assert
  EXPECT_FALSE(MaybeParseKeywordPathComponentValue("keywordvalue", "keyword"));
}

TEST_F(CruxAdsConditionMatcherKeywordPathComponentUtilTest,
       DoNotParseValueWhenKeywordDoesNotMatch) {
  // Act & Assert
  EXPECT_FALSE(
      MaybeParseKeywordPathComponentValue("other_keyword=value", "keyword"));
}

TEST_F(CruxAdsConditionMatcherKeywordPathComponentUtilTest,
       DoNotParseValueForEmptyPathComponent) {
  // Act & Assert
  EXPECT_FALSE(MaybeParseKeywordPathComponentValue("", "keyword"));
}

}  // namespace crux_ads
