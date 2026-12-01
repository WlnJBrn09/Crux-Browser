/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/time/time.h"
#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_util.h"
#include "crux/components/crux_ads/core/internal/creatives/conversions/test/campaign_conversion_test_util.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"
#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/ad_event_builder.h"
#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/test/ad_event_test_util.h"
#include "crux/components/crux_ads/core/internal/user_engagement/conversions/conversions.h"
#include "crux/components/crux_ads/core/internal/user_engagement/conversions/conversions_test_base.h"
#include "crux/components/crux_ads/core/internal/user_engagement/conversions/test/conversions_test_constants.h"
#include "crux/components/crux_ads/core/internal/user_engagement/conversions/test/conversions_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "crux/components/crux_ads/core/public/ad_units/ad_info.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConversionsNewTabPageAdTest
    : public test::CruxAdsConversionsTestBase {};

TEST_F(CruxAdsConversionsNewTabPageAdTest,
       ConvertViewedAdIfNewTabPageAdsAreEnabled) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  test::BuildAndSaveCampaignConversion(ad.campaign_id,
                                       test::kMatchingUrlPattern,
                                       /*observation_window=*/base::Days(3));
  test::RecordAdEvents(ad, {mojom::ConfirmationType::kServedImpression,
                            mojom::ConfirmationType::kViewedImpression});

  // Act & Assert
  base::RunLoop run_loop;
  VerifyOnDidConvertAdExpectation(ad, ConversionActionType::kViewThrough,
                                  run_loop.QuitClosure());
  conversions_->MaybeConvert(test::BuildDefaultConversionRedirectChain());
  run_loop.Run();
}

TEST_F(CruxAdsConversionsNewTabPageAdTest,
       DoNotConvertViewedAdIfNewTabPageBackgroundImagesAreDisabled) {
  // Arrange
  test::DisableNewTabPageBackgroundImages();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  test::BuildAndSaveCampaignConversion(ad.campaign_id,
                                       test::kMatchingUrlPattern,
                                       /*observation_window=*/base::Days(3));
  test::RecordAdEvents(ad, {mojom::ConfirmationType::kServedImpression,
                            mojom::ConfirmationType::kViewedImpression});

  // Act & Assert
  VerifyOnDidNotConvertAdExpectation();
  conversions_->MaybeConvert(test::BuildDefaultConversionRedirectChain());
}

TEST_F(CruxAdsConversionsNewTabPageAdTest,
       DoNotConvertViewedAdIfSponsoredAdsAreDisabled) {
  // Arrange
  test::DisableSponsoredAds();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  test::BuildAndSaveCampaignConversion(ad.campaign_id,
                                       test::kMatchingUrlPattern,
                                       /*observation_window=*/base::Days(3));
  test::RecordAdEvents(ad, {mojom::ConfirmationType::kServedImpression,
                            mojom::ConfirmationType::kViewedImpression});

  // Act & Assert
  VerifyOnDidNotConvertAdExpectation();
  conversions_->MaybeConvert(test::BuildDefaultConversionRedirectChain());
}

TEST_F(CruxAdsConversionsNewTabPageAdTest,
       DoNotConvertViewedAdForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  test::BuildAndSaveCampaignConversion(ad.campaign_id,
                                       test::kMatchingUrlPattern,
                                       /*observation_window=*/base::Days(3));

  // We do not record ad events for non-Rewards users.
  test::RecordAdEvents(ad, /*mojom_confirmation_types=*/{});

  // Act & Assert
  VerifyOnDidNotConvertAdExpectation();
  conversions_->MaybeConvert(test::BuildDefaultConversionRedirectChain());
}

TEST_F(CruxAdsConversionsNewTabPageAdTest,
       ConvertClickedAdIfNewTabPageAdsAreEnabled) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  test::BuildAndSaveCampaignConversion(ad.campaign_id,
                                       test::kMatchingUrlPattern,
                                       /*observation_window=*/base::Days(3));
  test::RecordAdEvents(ad, {mojom::ConfirmationType::kServedImpression,
                            mojom::ConfirmationType::kViewedImpression,
                            mojom::ConfirmationType::kClicked});

  // Act & Assert
  base::RunLoop run_loop;
  VerifyOnDidConvertAdExpectation(ad, ConversionActionType::kClickThrough,
                                  run_loop.QuitClosure());
  conversions_->MaybeConvert(test::BuildDefaultConversionRedirectChain());
  run_loop.Run();
}

TEST_F(CruxAdsConversionsNewTabPageAdTest,
       DoNotConvertClickedAdIfNewTabPageBackgroundImagesAreDisabled) {
  // Arrange
  test::DisableNewTabPageBackgroundImages();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  test::BuildAndSaveCampaignConversion(ad.campaign_id,
                                       test::kMatchingUrlPattern,
                                       /*observation_window=*/base::Days(3));
  test::RecordAdEvents(ad, {mojom::ConfirmationType::kServedImpression,
                            mojom::ConfirmationType::kViewedImpression,
                            mojom::ConfirmationType::kClicked});

  // Act & Assert
  VerifyOnDidNotConvertAdExpectation();
  conversions_->MaybeConvert(test::BuildDefaultConversionRedirectChain());
}

TEST_F(CruxAdsConversionsNewTabPageAdTest,
       DoNotConvertClickedAdIfSponsoredAdsAreDisabled) {
  // Arrange
  test::DisableSponsoredAds();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  test::BuildAndSaveCampaignConversion(ad.campaign_id,
                                       test::kMatchingUrlPattern,
                                       /*observation_window=*/base::Days(3));
  test::RecordAdEvents(ad, {mojom::ConfirmationType::kServedImpression,
                            mojom::ConfirmationType::kViewedImpression,
                            mojom::ConfirmationType::kClicked});

  // Act & Assert
  VerifyOnDidNotConvertAdExpectation();
  conversions_->MaybeConvert(test::BuildDefaultConversionRedirectChain());
}

TEST_F(CruxAdsConversionsNewTabPageAdTest,
       DoNotConvertClickedAdForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  test::BuildAndSaveCampaignConversion(ad.campaign_id,
                                       test::kMatchingUrlPattern,
                                       /*observation_window=*/base::Days(3));

  // We do not record ad events for non-Rewards users.
  test::RecordAdEvent(ad, mojom::ConfirmationType::kClicked);

  // Act & Assert
  VerifyOnDidNotConvertAdExpectation();
  conversions_->MaybeConvert(test::BuildDefaultConversionRedirectChain());
}

}  // namespace crux_ads
