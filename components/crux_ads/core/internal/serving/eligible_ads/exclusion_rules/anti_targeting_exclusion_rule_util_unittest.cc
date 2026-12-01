/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/eligible_ads/exclusion_rules/anti_targeting_exclusion_rule_util.h"

#include "crux/components/crux_ads/core/internal/history/test/site_history_test_util.h"
#include "crux/components/crux_ads/core/public/history/site_history.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsAntiTargetingExclusionRuleUtilTest, HasVisitedAntiTargetedSites) {
  // Arrange
  const SiteHistoryList site_history = test::BuildSiteHistory();

  const AntiTargetingSiteList anti_targeting_sites = {
      GURL("https://www.foo.com"), GURL("https://www.bar.com")};

  // Act & Assert
  EXPECT_TRUE(HasVisitedAntiTargetedSites(site_history, anti_targeting_sites));
}

TEST(CruxAdsAntiTargetingExclusionRuleUtilTest,
     HasVisitedCaseInsensitiveAntiTargetedSites) {
  // Arrange
  const SiteHistoryList site_history = test::BuildSiteHistory();

  const AntiTargetingSiteList anti_targeting_sites = {
      GURL("HTTPS://WWW.FOO.COM"), GURL("HTTPS://WWW.BAR.COM")};

  // Act & Assert
  EXPECT_TRUE(HasVisitedAntiTargetedSites(site_history, anti_targeting_sites));
}

TEST(CruxAdsAntiTargetingExclusionRuleUtilTest,
     HasNotVisitedAntiTargetedSites) {
  // Arrange
  const SiteHistoryList site_history = test::BuildSiteHistory();

  const AntiTargetingSiteList anti_targeting_sites = {
      GURL("https://www.brave.com"),
      GURL("https://www.basicattentiontoken.org")};

  // Act & Assert
  EXPECT_FALSE(HasVisitedAntiTargetedSites(site_history, anti_targeting_sites));
}

TEST(CruxAdsAntiTargetingExclusionRuleUtilTest,
     HasNotVisitedAntiTargetedInvalidSites) {
  // Arrange
  const SiteHistoryList site_history = test::BuildSiteHistory();

  const AntiTargetingSiteList anti_targeting_sites = {GURL("INVALID")};

  // Act & Assert
  EXPECT_FALSE(HasVisitedAntiTargetedSites(site_history, anti_targeting_sites));
}

TEST(CruxAdsAntiTargetingExclusionRuleUtilTest, HasNotVisitedIfNoSiteHistory) {
  // Arrange
  const AntiTargetingSiteList anti_targeting_sites = {GURL("INVALID")};

  // Act & Assert
  EXPECT_FALSE(
      HasVisitedAntiTargetedSites(/*site_history=*/{}, anti_targeting_sites));
}

TEST(CruxAdsAntiTargetingExclusionRuleUtilTest,
     HasNotVisitedIfNoAntiTargetedSites) {
  // Arrange
  const SiteHistoryList site_history = test::BuildSiteHistory();

  // Act & Assert
  EXPECT_FALSE(HasVisitedAntiTargetedSites(site_history, /*sites=*/{}));
}

TEST(CruxAdsAntiTargetingExclusionRuleUtilTest,
     HasNotVisitedIfNoSiteHistoryAndAntiTargetedSites) {
  // Act & Assert
  EXPECT_FALSE(HasVisitedAntiTargetedSites(/*site_history=*/{}, /*sites=*/{}));
}

}  // namespace crux_ads
