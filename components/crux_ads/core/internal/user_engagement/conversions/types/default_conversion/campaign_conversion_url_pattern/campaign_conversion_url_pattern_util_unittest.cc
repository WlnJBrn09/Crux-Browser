/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_engagement/conversions/types/default_conversion/campaign_conversion_url_pattern/campaign_conversion_url_pattern_util.h"

#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/creatives/conversions/campaign_conversion_info.h"
#include "crux/components/crux_ads/core/internal/creatives/conversions/test/campaign_conversion_test_util.h"
#include "crux/components/crux_ads/core/internal/user_engagement/conversions/test/conversions_test_constants.h"
#include "crux/components/crux_ads/core/internal/user_engagement/conversions/test/conversions_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsCampaignConversionUrlPatternUtilTest : public test::TestBase {};

TEST_F(CruxAdsCampaignConversionUrlPatternUtilTest,
       DoesCampaignConversionUrlPatternMatchRedirectChain) {
  // Arrange
  const CampaignConversionInfo campaign_conversion =
      test::BuildCampaignConversion(test::kCampaignId,
                                    test::kMatchingUrlPattern,
                                    /*observation_window=*/base::Days(3));

  // Act & Assert
  EXPECT_TRUE(DoesCampaignConversionUrlPatternMatchRedirectChain(
      campaign_conversion, test::BuildDefaultConversionRedirectChain()));
}

TEST_F(CruxAdsCampaignConversionUrlPatternUtilTest,
       DoesEmptyCampaignConversionUrlPatternNotMatchRedirectChain) {
  // Arrange
  const CampaignConversionInfo campaign_conversion =
      test::BuildCampaignConversion(test::kCampaignId,
                                    /*url_pattern=*/"",
                                    /*observation_window=*/base::Days(3));

  // Act & Assert
  EXPECT_FALSE(DoesCampaignConversionUrlPatternMatchRedirectChain(
      campaign_conversion, test::BuildDefaultConversionRedirectChain()));
}

TEST_F(CruxAdsCampaignConversionUrlPatternUtilTest,
       DoesCampaignConversionUrlPatternNotMatchRedirectChain) {
  // Arrange
  const CampaignConversionInfo campaign_conversion =
      test::BuildCampaignConversion(test::kCampaignId,
                                    test::kMismatchingUrlPattern,
                                    /*observation_window=*/base::Days(3));

  // Act & Assert
  EXPECT_FALSE(DoesCampaignConversionUrlPatternMatchRedirectChain(
      campaign_conversion, test::BuildDefaultConversionRedirectChain()));
}

}  // namespace crux_ads
