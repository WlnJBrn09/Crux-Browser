/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/permission_rules/media_permission_rule.h"

#include "base/test/scoped_feature_list.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/serving/permission_rules/permission_rule_feature.h"
#include "net/http/http_status_code.h"
#include "url/gurl.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsMediaPermissionRuleTest : public test::TestBase {};

TEST_F(CruxAdsMediaPermissionRuleTest, ShouldAllowIfMediaIsNotPlaying) {
  // Act & Assert
  EXPECT_TRUE(HasMediaPermission());
}

TEST_F(CruxAdsMediaPermissionRuleTest,
       ShouldAllowIfMediaIsStoppedForSingleTab) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      kPermissionRulesFeature);

  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  ads_client_notifier_.NotifyTabDidStartPlayingMedia(/*tab_id=*/1);

  ads_client_notifier_.NotifyTabDidStopPlayingMedia(/*tab_id=*/1);

  // Act & Assert
  EXPECT_TRUE(HasMediaPermission());
}

TEST_F(CruxAdsMediaPermissionRuleTest,
       ShouldAllowIfMediaIsStoppedOnMultipleTabs) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      kPermissionRulesFeature);

  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  ads_client_notifier_.NotifyTabDidStartPlayingMedia(/*tab_id=*/1);
  ads_client_notifier_.NotifyTabDidStartPlayingMedia(/*tab_id=*/2);

  ads_client_notifier_.NotifyTabDidStopPlayingMedia(/*tab_id=*/1);
  ads_client_notifier_.NotifyTabDidStopPlayingMedia(/*tab_id=*/2);

  // Act & Assert
  EXPECT_TRUE(HasMediaPermission());
}

TEST_F(CruxAdsMediaPermissionRuleTest,
       ShouldAllowIfMediaIsPlayingOnMultipleTabsButStoppedForVisibleTab) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      kPermissionRulesFeature);

  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  ads_client_notifier_.NotifyTabDidStartPlayingMedia(/*tab_id=*/1);
  ads_client_notifier_.NotifyTabDidStartPlayingMedia(/*tab_id=*/2);

  ads_client_notifier_.NotifyTabDidStopPlayingMedia(/*tab_id=*/1);

  // Act & Assert
  EXPECT_TRUE(HasMediaPermission());
}

TEST_F(CruxAdsMediaPermissionRuleTest,
       ShouldNotAllowIfMediaIsPlayingOnVisibleTab) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      kPermissionRulesFeature);

  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  ads_client_notifier_.NotifyTabDidStartPlayingMedia(/*tab_id=*/1);

  // Act & Assert
  EXPECT_FALSE(HasMediaPermission());
}

TEST_F(
    CruxAdsMediaPermissionRuleTest,
    ShouldAlwaysAllowIfMediaIsPlayingOnVisibleTabIfPermissionRuleIsDisabled) {
  // Arrange
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeatureWithParameters(
      kPermissionRulesFeature,
      {{"should_only_serve_ads_if_media_is_not_playing", "false"}});

  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  ads_client_notifier_.NotifyTabDidStartPlayingMedia(/*tab_id=*/1);

  // Act & Assert
  EXPECT_TRUE(HasMediaPermission());
}

TEST_F(CruxAdsMediaPermissionRuleTest,
       ShouldNotAllowIfMediaIsPlayingOnMultipleTabs) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      kPermissionRulesFeature);

  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  ads_client_notifier_.NotifyTabDidStartPlayingMedia(/*tab_id=*/1);
  ads_client_notifier_.NotifyTabDidStartPlayingMedia(/*tab_id=*/2);

  // Act & Assert
  EXPECT_FALSE(HasMediaPermission());
}

TEST_F(CruxAdsMediaPermissionRuleTest,
       ShouldNotAllowIfMediaIsPlayingOnMultipleTabsButStoppedForOccludedTab) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      kPermissionRulesFeature);

  tab_helper_.OpenTab(
      /*tab_id=*/1,
      /*redirect_chain=*/{GURL("https://brave.com")}, net::HTTP_OK);

  ads_client_notifier_.NotifyTabDidStartPlayingMedia(/*tab_id=*/1);
  ads_client_notifier_.NotifyTabDidStartPlayingMedia(/*tab_id=*/2);

  ads_client_notifier_.NotifyTabDidStopPlayingMedia(/*tab_id=*/2);

  // Act & Assert
  EXPECT_FALSE(HasMediaPermission());
}

}  // namespace crux_ads
