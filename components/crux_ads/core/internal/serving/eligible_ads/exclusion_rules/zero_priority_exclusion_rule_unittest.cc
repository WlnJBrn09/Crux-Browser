/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/eligible_ads/exclusion_rules/zero_priority_exclusion_rule.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/creatives/creative_ad_info.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsZeroPriorityExclusionRuleTest : public test::TestBase {
 protected:
  const ZeroPriorityExclusionRule exclusion_rule_;
};

TEST_F(CruxAdsZeroPriorityExclusionRuleTest,
       ShouldIncludeIfPriorityIsNonZero) {
  // Arrange
  CreativeAdInfo creative_ad;
  creative_ad.priority = 1;

  // Act & Assert
  EXPECT_TRUE(exclusion_rule_.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsZeroPriorityExclusionRuleTest, ShouldExcludeIfPriorityIsZero) {
  // Arrange
  CreativeAdInfo creative_ad;
  creative_ad.priority = 0;

  // Act & Assert
  EXPECT_FALSE(exclusion_rule_.ShouldInclude(creative_ad));
}

}  // namespace crux_ads
