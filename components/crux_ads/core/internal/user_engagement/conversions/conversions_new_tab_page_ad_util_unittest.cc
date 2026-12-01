/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <cstddef>

#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"
#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/ad_event_builder.h"
#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/ad_event_info.h"
#include "crux/components/crux_ads/core/internal/user_engagement/conversions/conversions_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "crux/components/crux_ads/core/public/ad_units/ad_info.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConversionsNewTabPageAdUtilTest : public test::TestBase {};

TEST_F(CruxAdsConversionsNewTabPageAdUtilTest, AllowedToConvertViewedAdEvent) {
  // Arrange
  const AdInfo ad =
      test::BuildAd(mojom::AdType::kNewTabPageAd, /*use_random_uuids=*/
                    true);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_TRUE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(
    CruxAdsConversionsNewTabPageAdUtilTest,
    NotAllowedToConvertViewedAdEventIfNewTabPageBackgroundImagesAreDisabled) {
  // Arrange
  test::DisableNewTabPageBackgroundImages();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_FALSE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsNewTabPageAdUtilTest,
       NotAllowedToConvertViewedAdEventIfSponsoredAdsAreDisabled) {
  // Arrange
  test::DisableSponsoredAds();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_FALSE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsNewTabPageAdUtilTest,
       NotAllowedToConvertViewedAdEventForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_FALSE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsNewTabPageAdUtilTest,
       AllowedToConvertClickedAdEvent) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event = BuildAdEvent(
      ad, mojom::ConfirmationType::kClicked, /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_TRUE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(
    CruxAdsConversionsNewTabPageAdUtilTest,
    NotAllowedToConvertClickedAdEventIfNewTabPageBackgroundImagesAreDisabled) {
  // Arrange
  test::DisableNewTabPageBackgroundImages();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event = BuildAdEvent(
      ad, mojom::ConfirmationType::kClicked, /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_FALSE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsNewTabPageAdUtilTest,
       NotAllowedToConvertClickedAdEventIfSponsoredAdsAreDisabled) {
  // Arrange
  test::DisableSponsoredAds();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event = BuildAdEvent(
      ad, mojom::ConfirmationType::kClicked, /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_FALSE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsNewTabPageAdUtilTest,
       NotAllowedToConvertClickedAdEventForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event = BuildAdEvent(
      ad, mojom::ConfirmationType::kClicked, /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_FALSE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsNewTabPageAdUtilTest,
       NotAllowedToConvertNonViewedOrClickedAdEvents) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);

  // Act & Assert
  for (size_t i = 0;
       i < static_cast<size_t>(mojom::ConfirmationType::kMaxValue); ++i) {
    const auto confirmation_type = static_cast<mojom::ConfirmationType>(i);
    if (confirmation_type == mojom::ConfirmationType::kViewedImpression ||
        confirmation_type == mojom::ConfirmationType::kClicked) {
      continue;
    }

    const AdEventInfo ad_event =
        BuildAdEvent(ad, confirmation_type, /*created_at=*/test::Now());
    EXPECT_FALSE(IsAllowedToConvertAdEvent(ad_event));
  }
}

}  // namespace crux_ads
