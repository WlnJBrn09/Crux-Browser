/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/eligible_ads/exclusion_rules/exclusion_rule_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsExclusionRuleFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kExclusionRulesFeature));
}

TEST(CruxAdsExclusionRuleFeatureTest,
     ShouldExcludeAdIfDismissedWithinTimeWindow) {
  // Act & Assert
  EXPECT_EQ(base::Hours(0), kShouldExcludeAdIfDismissedWithinTimeWindow.Get());
}

TEST(CruxAdsExclusionRuleFeatureTest,
     ShouldExcludeAdIfLandedOnPageWithinTimeWindow) {
  // Act & Assert
  EXPECT_EQ(base::Hours(0),
            kShouldExcludeAdIfLandedOnPageWithinTimeWindow.Get());
}

TEST(CruxAdsExclusionRuleFeatureTest,
     ShouldExcludeAdIfCreativeInstanceExceedsPerHourCap) {
  // Act & Assert
  EXPECT_EQ(1U, kShouldExcludeAdIfCreativeInstanceExceedsPerHourCap.Get());
}

TEST(CruxAdsExclusionRuleFeatureTest,
     ShouldExcludeAdIfCreativeSetExceedsConversionCap) {
  // Act & Assert
  EXPECT_EQ(0U, kShouldExcludeAdIfCreativeSetExceedsConversionCap.Get());
}

}  // namespace crux_ads
