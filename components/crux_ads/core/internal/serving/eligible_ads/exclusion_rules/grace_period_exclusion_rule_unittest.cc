/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/eligible_ads/exclusion_rules/grace_period_exclusion_rule.h"

#include "base/time/time.h"
#include "crux/components/crux_ads/core/internal/common/test/local_state_pref_value_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/profile_pref_value_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/creatives/creative_ad_info.h"
#include "crux/components/crux_ads/core/internal/global_state/global_state.h"
#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/test/ad_event_builder_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

namespace {
constexpr base::TimeDelta kGracePeriod = base::Days(3);
}  // namespace

class CruxAdsGracePeriodExclusionRuleTest : public test::TestBase {
 protected:
  void SetUpMocks() override {
    test::SetLocalStateTimePrefValue(prefs::kFirstRunAt, base::Time::Now());
    test::SetProfileTimeDeltaPrefValue(prefs::kGracePeriod, kGracePeriod);
  }

  const GracePeriodExclusionRule exclusion_rule_;
};

TEST_F(CruxAdsGracePeriodExclusionRuleTest,
       ShouldIncludeIfWithinGracePeriodWhenDebugIsEnabled) {
  // Arrange
  ASSERT_TRUE(GlobalState::HasInstance());
  GlobalState::GetInstance()->CommandLineSwitches().should_debug = true;

  FastForwardClockBy(kGracePeriod - base::Milliseconds(1));

  CreativeAdInfo creative_ad;
  creative_ad.metric_type = mojom::NewTabPageAdMetricType::kDisabled;

  // Act & Assert
  EXPECT_TRUE(exclusion_rule_.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsGracePeriodExclusionRuleTest,
       ShouldIncludeIfOutsideGracePeriodWhenDebugIsEnabled) {
  // Arrange
  ASSERT_TRUE(GlobalState::HasInstance());
  GlobalState::GetInstance()->CommandLineSwitches().should_debug = true;

  FastForwardClockBy(kGracePeriod);

  CreativeAdInfo creative_ad;
  creative_ad.metric_type = mojom::NewTabPageAdMetricType::kDisabled;

  // Act & Assert
  EXPECT_TRUE(exclusion_rule_.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsGracePeriodExclusionRuleTest,
       ShouldIncludeIfWithinGracePeriodForDisabledMetrics) {
  // Arrange
  FastForwardClockBy(kGracePeriod - base::Milliseconds(1));

  CreativeAdInfo creative_ad;
  creative_ad.metric_type = mojom::NewTabPageAdMetricType::kDisabled;

  // Act & Assert
  EXPECT_TRUE(exclusion_rule_.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsGracePeriodExclusionRuleTest,
       ShouldIncludeIfOutsideGracePeriodForDisabledMetrics) {
  // Arrange
  FastForwardClockBy(kGracePeriod);

  CreativeAdInfo creative_ad;
  creative_ad.metric_type = mojom::NewTabPageAdMetricType::kDisabled;

  // Act & Assert
  EXPECT_TRUE(exclusion_rule_.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsGracePeriodExclusionRuleTest,
       ShouldExcludeIfWithinGracePeriodForConfirmationMetrics) {
  // Arrange
  CreativeAdInfo creative_ad;
  creative_ad.metric_type = mojom::NewTabPageAdMetricType::kConfirmation;

  // Act & Assert
  EXPECT_FALSE(exclusion_rule_.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsGracePeriodExclusionRuleTest,
       ShouldExcludeIfWithinGracePeriodOnTheCuspForConfirmationMetrics) {
  // Arrange
  FastForwardClockBy(kGracePeriod - base::Milliseconds(1));

  CreativeAdInfo creative_ad;
  creative_ad.metric_type = mojom::NewTabPageAdMetricType::kConfirmation;

  // Act & Assert
  EXPECT_FALSE(exclusion_rule_.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsGracePeriodExclusionRuleTest,
       ShouldIncludeIfOutsideGracePeriodForConfirmationMetrics) {
  // Arrange
  FastForwardClockBy(kGracePeriod);

  CreativeAdInfo creative_ad;
  creative_ad.metric_type = mojom::NewTabPageAdMetricType::kConfirmation;

  // Act & Assert
  EXPECT_TRUE(exclusion_rule_.ShouldInclude(creative_ad));
}

}  // namespace crux_ads
