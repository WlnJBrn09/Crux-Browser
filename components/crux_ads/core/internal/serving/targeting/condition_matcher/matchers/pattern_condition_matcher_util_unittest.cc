/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/targeting/condition_matcher/matchers/pattern_condition_matcher_util.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsPatternConditionMatcherUtilTest : public test::TestBase {};

TEST_F(CruxAdsPatternConditionMatcherUtilTest, MatchPattern) {
  // Act & Assert
  EXPECT_TRUE(MatchPattern("foo.baz.bar", "foo?baz.*"));
}

TEST_F(CruxAdsPatternConditionMatcherUtilTest, MatchEmptyPattern) {
  // Act & Assert
  EXPECT_TRUE(MatchPattern("", ""));
}

TEST_F(CruxAdsPatternConditionMatcherUtilTest, MatchEscapedPattern) {
  // Act & Assert
  EXPECT_TRUE(MatchPattern(R"(*.bar.?)", R"(\*.bar.\?)"));
}

TEST_F(CruxAdsPatternConditionMatcherUtilTest, DoNotMatchPattern) {
  // Act & Assert
  EXPECT_FALSE(MatchPattern("foo.baz.bar", "bar.*.foo"));
}

}  // namespace crux_ads
