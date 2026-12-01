/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/eligible_ads/exclusion_rules/conversion_exclusion_rule.h"

#include "base/test/scoped_feature_list.h"
#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/internal/creatives/creative_ad_info.h"
#include "crux/components/crux_ads/core/internal/serving/eligible_ads/exclusion_rules/exclusion_rule_feature.h"
#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/test/ad_event_builder_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConversionExclusionRuleTest : public test::TestBase {};

TEST_F(CruxAdsConversionExclusionRuleTest,
       ShouldIncludeIfThereIsNoConversionHistory) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      kExclusionRulesFeature);

  CreativeAdInfo creative_ad;
  creative_ad.creative_set_id = test::kCreativeSetId;

  const ConversionExclusionRule exclusion_rule(/*ad_events=*/{});

  // Act & Assert
  EXPECT_TRUE(exclusion_rule.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsConversionExclusionRuleTest,
       ShouldExcludeIfSameCreativeSetHasAlreadyConverted) {
  // Arrange
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeatureWithParameters(
      kExclusionRulesFeature,
      {{"should_exclude_ad_if_creative_set_exceeds_conversion_cap", "1"}});

  CreativeAdInfo creative_ad;
  creative_ad.creative_set_id = test::kCreativeSetId;

  AdEventList ad_events;
  const AdEventInfo ad_event = test::BuildAdEvent(
      creative_ad, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kConversion,
      /*created_at=*/test::Now(), /*use_random_uuids=*/false);
  ad_events.push_back(ad_event);

  const ConversionExclusionRule exclusion_rule(ad_events);

  // Act & Assert
  EXPECT_FALSE(exclusion_rule.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsConversionExclusionRuleTest,
       ShouldAlwaysIncludeIfConversionCapIsSetToZero) {
  // Arrange
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeatureWithParameters(
      kExclusionRulesFeature,
      {{"should_exclude_ad_if_creative_set_exceeds_conversion_cap", "0"}});

  CreativeAdInfo creative_ad;
  creative_ad.creative_set_id = test::kCreativeSetId;

  AdEventList ad_events;
  const AdEventInfo ad_event = test::BuildAdEvent(
      creative_ad, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kConversion,
      /*created_at=*/test::Now(), /*use_random_uuids=*/false);
  ad_events.push_back(ad_event);
  ad_events.push_back(ad_event);
  ad_events.push_back(ad_event);

  const ConversionExclusionRule exclusion_rule(ad_events);

  // Act & Assert
  EXPECT_TRUE(exclusion_rule.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsConversionExclusionRuleTest,
       ShouldIncludeIfNotExceededConversionCap) {
  // Arrange
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeatureWithParameters(
      kExclusionRulesFeature,
      {{"should_exclude_ad_if_creative_set_exceeds_conversion_cap", "7"}});

  CreativeAdInfo creative_ad;
  creative_ad.creative_set_id = test::kCreativeSetId;

  AdEventList ad_events;
  const AdEventInfo ad_event = test::BuildAdEvent(
      creative_ad, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kConversion,
      /*created_at=*/test::Now(), /*use_random_uuids=*/false);
  for (size_t i = 0;
       i < kShouldExcludeAdIfCreativeSetExceedsConversionCap.Get() - 1; ++i) {
    ad_events.push_back(ad_event);
  }

  const ConversionExclusionRule exclusion_rule(ad_events);

  // Act & Assert
  EXPECT_TRUE(exclusion_rule.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsConversionExclusionRuleTest,
       ShouldExcludeIfExceededConversionCap) {
  // Arrange
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeatureWithParameters(
      kExclusionRulesFeature,
      {{"should_exclude_ad_if_creative_set_exceeds_conversion_cap", "7"}});

  CreativeAdInfo creative_ad;
  creative_ad.creative_set_id = test::kCreativeSetId;

  AdEventList ad_events;
  const AdEventInfo ad_event = test::BuildAdEvent(
      creative_ad, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kConversion,
      /*created_at=*/test::Now(), /*use_random_uuids=*/false);
  for (size_t i = 0;
       i < kShouldExcludeAdIfCreativeSetExceedsConversionCap.Get(); ++i) {
    ad_events.push_back(ad_event);
  }

  const ConversionExclusionRule exclusion_rule(ad_events);

  // Act & Assert
  EXPECT_FALSE(exclusion_rule.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsConversionExclusionRuleTest,
       ShouldIncludeIfCreativeSetHasNotAlreadyConverted) {
  // Arrange
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeatureWithParameters(
      kExclusionRulesFeature,
      {{"should_exclude_ad_if_creative_set_exceeds_conversion_cap", "1"}});

  CreativeAdInfo creative_ad_1;
  creative_ad_1.creative_set_id = test::kCreativeSetId;

  CreativeAdInfo creative_ad_2;
  creative_ad_2.creative_set_id = test::kAnotherCreativeSetId;

  AdEventList ad_events;
  const AdEventInfo ad_event = test::BuildAdEvent(
      creative_ad_2, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kConversion,
      /*created_at=*/test::Now(), /*use_random_uuids=*/false);
  ad_events.push_back(ad_event);

  const ConversionExclusionRule exclusion_rule(ad_events);

  // Act & Assert
  EXPECT_TRUE(exclusion_rule.ShouldInclude(creative_ad_1));
}

}  // namespace crux_ads
