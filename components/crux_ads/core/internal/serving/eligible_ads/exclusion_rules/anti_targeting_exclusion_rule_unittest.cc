/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/eligible_ads/exclusion_rules/anti_targeting_exclusion_rule.h"

#include <memory>
#include <string_view>

#include "base/test/run_until.h"
#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/resources/resource_load_state_types.h"
#include "crux/components/crux_ads/core/internal/common/resources/test/country_components_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/creatives/creative_ad_info.h"
#include "crux/components/crux_ads/core/internal/targeting/behavioral/anti_targeting/resource/anti_targeting_resource.h"
#include "url/gurl.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

namespace {
constexpr std::string_view kAntiTargetedSite = "https://www.brave.com";
}  // namespace

class CruxAdsAntiTargetingExclusionRuleTest : public test::TestBase {
 protected:
  void SetUp() override {
    test::TestBase::SetUp();

    resource_ = std::make_unique<AntiTargetingResource>();
  }

  std::unique_ptr<AntiTargetingResource> resource_;
};

TEST_F(CruxAdsAntiTargetingExclusionRuleTest,
       ShouldIncludeIfResourceIsNotInitialized) {
  // Arrange
  const AntiTargetingExclusionRule exclusion_rule(
      *resource_, /*site_history=*/{GURL(kAntiTargetedSite)});

  CreativeAdInfo creative_ad;
  creative_ad.creative_set_id = test::kCreativeSetId;

  // Act & Assert
  EXPECT_TRUE(exclusion_rule.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsAntiTargetingExclusionRuleTest,
       ShouldIncludeIfNotVisitedAntiTargetedSiteForCreativeSet) {
  // Arrange
  ads_client_notifier_.NotifyResourceComponentDidChange(
      test::kCountryComponentManifestVersion, test::kCountryComponentId);
  ASSERT_TRUE(base::test::RunUntil([this] { return resource_->GetLoadState() == ResourceLoadStateType::kLoaded; }));

  const AntiTargetingExclusionRule exclusion_rule(
      *resource_, /*site_history=*/{GURL(kAntiTargetedSite)});

  CreativeAdInfo creative_ad;
  creative_ad.creative_set_id = test::kMissingCreativeSetId;

  // Act & Assert
  EXPECT_TRUE(exclusion_rule.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsAntiTargetingExclusionRuleTest,
       ShouldIncludeIfNotVisitedAntiTargetedSite) {
  // Arrange
  ads_client_notifier_.NotifyResourceComponentDidChange(
      test::kCountryComponentManifestVersion, test::kCountryComponentId);
  ASSERT_TRUE(base::test::RunUntil([this] { return resource_->GetLoadState() == ResourceLoadStateType::kLoaded; }));

  const AntiTargetingExclusionRule exclusion_rule(
      *resource_, /*site_history=*/{GURL("https://www.foo.com")});

  CreativeAdInfo creative_ad;
  creative_ad.creative_set_id = test::kCreativeSetId;

  // Act & Assert
  EXPECT_TRUE(exclusion_rule.ShouldInclude(creative_ad));
}

TEST_F(CruxAdsAntiTargetingExclusionRuleTest,
       ShouldExcludeIfVisitedAntiTargetedSite) {
  // Arrange
  ads_client_notifier_.NotifyResourceComponentDidChange(
      test::kCountryComponentManifestVersion, test::kCountryComponentId);
  ASSERT_TRUE(base::test::RunUntil([this] { return resource_->GetLoadState() == ResourceLoadStateType::kLoaded; }));

  const AntiTargetingExclusionRule exclusion_rule(
      *resource_, /*site_history=*/{GURL(kAntiTargetedSite)});

  CreativeAdInfo creative_ad;
  creative_ad.creative_set_id = test::kCreativeSetId;

  // Act & Assert
  EXPECT_FALSE(exclusion_rule.ShouldInclude(creative_ad));
}

}  // namespace crux_ads
