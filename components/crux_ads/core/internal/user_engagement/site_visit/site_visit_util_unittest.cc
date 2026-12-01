/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_engagement/site_visit/site_visit_util.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "net/http/http_status_code.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsSiteVisitUtilTest : public test::TestBase {};

TEST_F(CruxAdsSiteVisitUtilTest,
       AllowNewTabPageAdPageLandIfRewardsUserAndNewTabPageAdsAreEnabled) {
  // Act & Assert
  EXPECT_TRUE(IsAllowedToLandOnPage(mojom::AdType::kNewTabPageAd));
}

TEST_F(
    CruxAdsSiteVisitUtilTest,
    DoNotAllowNewTabPageAdPageLandIfRewardsUserAndNewTabPageBackgroundImagesAreDisabled) {
  // Arrange
  test::DisableNewTabPageBackgroundImages();

  // Act & Assert
  EXPECT_FALSE(IsAllowedToLandOnPage(mojom::AdType::kNewTabPageAd));
}

TEST_F(CruxAdsSiteVisitUtilTest,
       DoNotAllowNewTabPageAdPageLandIfRewardsUserAndSponsoredAdsAreDisabled) {
  // Arrange
  test::DisableSponsoredAds();

  // Act & Assert
  EXPECT_FALSE(IsAllowedToLandOnPage(mojom::AdType::kNewTabPageAd));
}

TEST_F(
    CruxAdsSiteVisitUtilTest,
    DoNotAllowNewTabPageAdPageLandIfNonRewardsUserAndNewTabPageAdsAreEnabled) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
  EXPECT_FALSE(IsAllowedToLandOnPage(mojom::AdType::kNewTabPageAd));
}

TEST_F(
    CruxAdsSiteVisitUtilTest,
    DoNotAllowNewTabPageAdPageLandIfNonRewardsUserAndNewTabPageBackgroundImagesAreDisabled) {
  // Arrange
  test::DisableCruxRewards();
  test::DisableNewTabPageBackgroundImages();

  // Act & Assert
  EXPECT_FALSE(IsAllowedToLandOnPage(mojom::AdType::kNewTabPageAd));
}

TEST_F(CruxAdsSiteVisitUtilTest,
       AllowNotificationAdPageLandIfRewardsUserWithNotificationAdsEnabled) {
  // Act & Assert
  EXPECT_TRUE(IsAllowedToLandOnPage(mojom::AdType::kNotificationAd));
}

TEST_F(
    CruxAdsSiteVisitUtilTest,
    DoNotAllowNotificationAdPageLandIfRewardsUserWithNotificationAdsDisabled) {
  // Arrange
  test::DisableNotificationAds();

  // Act & Assert
  EXPECT_FALSE(IsAllowedToLandOnPage(mojom::AdType::kNotificationAd));
}

TEST_F(CruxAdsSiteVisitUtilTest,
       DoNotAllowNotificationAdPageLandIfNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
  EXPECT_FALSE(IsAllowedToLandOnPage(mojom::AdType::kNotificationAd));
}

TEST_F(CruxAdsSiteVisitUtilTest,
       AllowSearchResultAdPageLandIfRewardsUserAndSponsoredAdsAreEnabled) {
  // Act & Assert
  EXPECT_TRUE(IsAllowedToLandOnPage(mojom::AdType::kSearchResultAd));
}

TEST_F(
    CruxAdsSiteVisitUtilTest,
    DoNotAllowSearchResultAdPageLandIfRewardsUserAndSponsoredAdsAreDisabled) {
  // Arrange
  test::DisableSponsoredAds();

  // Act & Assert
  EXPECT_FALSE(IsAllowedToLandOnPage(mojom::AdType::kSearchResultAd));
}

TEST_F(
    CruxAdsSiteVisitUtilTest,
    DoNotAllowSearchResultAdPageLandIfNonRewardsUserAndSponsoredAdsAreEnabled) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
  EXPECT_FALSE(IsAllowedToLandOnPage(mojom::AdType::kSearchResultAd));
}

TEST_F(CruxAdsSiteVisitUtilTest, ShouldResumePageLand) {
  // Arrange
  ads_client_notifier_.NotifyBrowserDidBecomeActive();
  ads_client_notifier_.NotifyBrowserDidEnterForeground();

  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  // Act & Assert
  EXPECT_TRUE(ShouldResumePageLand(/*tab_id=*/1));
}

TEST_F(CruxAdsSiteVisitUtilTest, ShouldNotResumePageLandIfTabIsOccluded) {
  // Arrange
  ads_client_notifier_.NotifyBrowserDidBecomeActive();
  ads_client_notifier_.NotifyBrowserDidEnterForeground();

  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);
  tab_helper_.OpenTab(
      /*tab_id=*/2,
      /*redirect_chain=*/{GURL("https://basicattentiontoken.org")},
      net::HTTP_OK);

  // Act & Assert
  EXPECT_FALSE(ShouldResumePageLand(/*tab_id=*/1));
}

TEST_F(CruxAdsSiteVisitUtilTest, ShouldNotResumePageLandIfBrowserIsInactive) {
  // Arrange
  ads_client_notifier_.NotifyBrowserDidResignActive();
  ads_client_notifier_.NotifyBrowserDidEnterForeground();

  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  // Act & Assert
  EXPECT_FALSE(ShouldResumePageLand(/*tab_id=*/1));
}

TEST_F(CruxAdsSiteVisitUtilTest,
       ShouldNotResumePageLandIfBrowserDidEnterBackground) {
  // Arrange
  ads_client_notifier_.NotifyBrowserDidBecomeActive();
  ads_client_notifier_.NotifyBrowserDidEnterBackground();

  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  // Act & Assert
  EXPECT_FALSE(ShouldResumePageLand(/*tab_id=*/1));
}

TEST_F(CruxAdsSiteVisitUtilTest, DidLandOnPage) {
  // Arrange
  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  // Act & Assert
  EXPECT_TRUE(DidLandOnPage(/*tab_id=*/1, GURL("https://brave.com")));
}

TEST_F(CruxAdsSiteVisitUtilTest, DoNotLandOnPageForClosedTab) {
  // Arrange
  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  ads_client_notifier_.NotifyDidCloseTab(/*tab_id=*/1);

  // Act & Assert
  EXPECT_FALSE(DidLandOnPage(/*tab_id=*/1, GURL("https://brave.com")));
}

TEST_F(CruxAdsSiteVisitUtilTest, DoNotLandOnPageForDomainOrHostMismatch) {
  // Arrange
  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://foo.com")}, net::HTTP_OK);

  // Act & Assert
  EXPECT_FALSE(DidLandOnPage(/*tab_id=*/1, GURL("https://brave.com")));
}

}  // namespace crux_ads
