/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_engagement/conversions/conversions_util.h"

#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"
#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/ad_event_builder.h"
#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/ad_event_info.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "crux/components/crux_ads/core/public/ad_units/ad_info.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConversionsUtilTest : public test::TestBase {};

TEST_F(CruxAdsConversionsUtilTest, IsAllowedToConvertNewTabPageAdEvent) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNewTabPageAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_TRUE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(
    CruxAdsConversionsUtilTest,
    IsNotAllowedToConvertNewTabPageAdEventIfNewTabPageBackgroundImagesAreDisabled) {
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

TEST_F(CruxAdsConversionsUtilTest,
       IsNotAllowedToConvertNewTabPageAdEventIfSponsoredAdsAreDisabled) {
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

TEST_F(CruxAdsConversionsUtilTest,
       IsNotAllowedToConvertNewTabPageAdEventForNonRewardsUser) {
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

TEST_F(CruxAdsConversionsUtilTest, IsAllowedToConvertNotificationAdEvent) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNotificationAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_TRUE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsUtilTest,
       IsNotAllowedToConvertNotificationAdEventIfNotificationAdsAreDisabled) {
  // Arrange
  test::DisableNotificationAds();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNotificationAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_FALSE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsUtilTest,
       IsNotAllowedToConvertNotificationAdEventForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  const AdInfo ad = test::BuildAd(mojom::AdType::kNotificationAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_FALSE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsUtilTest, IsAllowedToConvertSearchResultAdEvent) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kSearchResultAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_TRUE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsUtilTest,
       IsNotAllowedToConvertSearchResultAdEventIfSponsoredAdsAreDisabled) {
  // Arrange
  test::DisableSponsoredAds();

  const AdInfo ad = test::BuildAd(mojom::AdType::kSearchResultAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_FALSE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsUtilTest,
       IsAllowedToConvertSearchResultAdEventForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  const AdInfo ad = test::BuildAd(mojom::AdType::kSearchResultAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kClicked,
                   /*created_at=*/test::Now());

  // Act & Assert
  EXPECT_TRUE(IsAllowedToConvertAdEvent(ad_event));
}

TEST_F(CruxAdsConversionsUtilTest, DidAdEventOccurWithinObservationWindow) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNotificationAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  AdvanceClockBy(base::Days(1));

  // Act & Assert
  EXPECT_TRUE(DidAdEventOccurWithinObservationWindow(
      ad_event, /*observation_window=*/base::Days(1)));
}

TEST_F(CruxAdsConversionsUtilTest, BuildAttemptedAdEventKey) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNotificationAd,
                                  /*use_random_uuids=*/true);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kClicked,
                   /*created_at=*/test::Now());
  ASSERT_TRUE(ad_event.created_at);

  // Act & Assert
  EXPECT_EQ(
      AttemptedAdEventKey(ad_event.placement_id, ad_event.confirmation_type,
                          *ad_event.created_at),
      BuildAttemptedAdEventKey(ad_event));
}

TEST_F(CruxAdsConversionsUtilTest,
       BuildAttemptedAdEventKeyWithDefaultCreatedAt) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNotificationAd,
                                  /*use_random_uuids=*/true);
  AdEventInfo ad_event = BuildAdEvent(ad, mojom::ConfirmationType::kClicked,
                                      /*created_at=*/test::Now());
  ad_event.created_at.reset();

  // Act & Assert
  EXPECT_EQ(AttemptedAdEventKey(ad_event.placement_id,
                                ad_event.confirmation_type, base::Time::Now()),
            BuildAttemptedAdEventKey(ad_event));
}

TEST_F(CruxAdsConversionsUtilTest, DidAdEventOccurOutsideObservationWindow) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNotificationAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());

  AdvanceClockBy(base::Days(1) + base::Milliseconds(1));

  // Act & Assert
  EXPECT_FALSE(DidAdEventOccurWithinObservationWindow(
      ad_event, /*observation_window=*/base::Days(1)));
}

}  // namespace crux_ads
