/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/creatives/conversions/campaign_conversion_builder.h"

#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/internal/creatives/conversions/campaign_conversion_info.h"
#include "crux/components/crux_ads/core/internal/creatives/search_result_ads/test/creative_search_result_ad_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsCampaignConversionBuilderTest : public test::TestBase {};

TEST_F(CruxAdsCampaignConversionBuilderTest,
       FromMojomMaybeBuildCampaignConversion) {
  // Arrange
  const mojom::CreativeSearchResultAdInfoPtr mojom_creative_ad =
      test::BuildCreativeSearchResultAdWithConversion(
          /*use_random_uuids=*/false);

  // Act
  std::optional<CampaignConversionInfo> campaign_conversion =
      FromMojomMaybeBuildCampaignConversion(mojom_creative_ad);
  ASSERT_TRUE(campaign_conversion);

  // Assert
  EXPECT_THAT(*campaign_conversion,
              ::testing::FieldsAre(test::kCampaignId,
                                   /*url_pattern*/ "https://brave.com/*",
                                   /*observation_window*/ base::Days(3),
                                   /*expire_at*/ test::Now() + base::Days(3)));
}

TEST_F(CruxAdsCampaignConversionBuilderTest,
       DoNotBuildCampaignConversionIfUrlPatternIsAbsent) {
  // Arrange
  const mojom::CreativeSearchResultAdInfoPtr mojom_creative_ad =
      test::BuildCreativeSearchResultAdWithConversion(
          /*use_random_uuids=*/false);
  mojom_creative_ad->campaign_conversion->url_pattern.reset();

  // Act & Assert
  EXPECT_FALSE(FromMojomMaybeBuildCampaignConversion(mojom_creative_ad));
}

TEST_F(CruxAdsCampaignConversionBuilderTest,
       DoNotBuildCampaignConversionIfAdDoesNotSupportConversions) {
  // Arrange
  const mojom::CreativeSearchResultAdInfoPtr mojom_creative_ad =
      test::BuildCreativeSearchResultAd(/*use_random_uuids=*/false);

  // Act & Assert
  EXPECT_FALSE(FromMojomMaybeBuildCampaignConversion(mojom_creative_ad));
}

}  // namespace crux_ads
