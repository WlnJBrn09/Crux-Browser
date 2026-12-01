/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/url/url_util_internal.h"

#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads::internal {

TEST(CruxAdsUrlUtilInternalTest, HasUrlSearchQueryNameAndValue) {
  // Act & Assert
  EXPECT_TRUE(HasSearchQuery(GURL("https://xyzzy.com/?search=thud")));
}

TEST(CruxAdsUrlUtilInternalTest, DoesNotHaveUrlSearchQueryName) {
  // Act & Assert
  EXPECT_FALSE(HasSearchQuery(GURL("https://xyzzy.com/?foo=bar")));
}

TEST(CruxAdsUrlUtilInternalTest, HasUrlSearchQueryNameAndEmptyValue) {
  // Act & Assert
  EXPECT_FALSE(HasSearchQuery(GURL("https://xyzzy.com/?search=")));
}

TEST(CruxAdsUrlUtilInternalTest, HasSearchQueryNameWithNoValue) {
  // Act & Assert
  EXPECT_FALSE(HasSearchQuery(GURL("https://xyzzy.com/?search")));
}

TEST(CruxAdsUrlUtilInternalTest, DoesETLDPlusOneContainWildcards) {
  // Act & Assert
  EXPECT_TRUE(DoesETLDPlusOneContainWildcards(GURL("https://*.appspot.com")));
  EXPECT_TRUE(DoesETLDPlusOneContainWildcards(GURL("https://*.com")));
}

TEST(CruxAdsUrlUtilInternalTest, DoesETLDPlusOneNotContainWildcards) {
  // Act & Assert
  EXPECT_FALSE(DoesETLDPlusOneContainWildcards(GURL("https://*.xyzzy.com")));
  EXPECT_FALSE(
      DoesETLDPlusOneContainWildcards(GURL("https://*.r.appspot.com")));
}

TEST(CruxAdsUrlUtilInternalTest, HostHasRegistryControlledDomain) {
  // Act & Assert
  EXPECT_TRUE(HostHasRegistryControlledDomain("mysite.appspot.com"));
  EXPECT_TRUE(HostHasRegistryControlledDomain("https://www.google.co.uk"));
  EXPECT_TRUE(HostHasRegistryControlledDomain("https://google.co.uk"));
  EXPECT_TRUE(HostHasRegistryControlledDomain("https://foo.aeroclub.aero"));
  EXPECT_TRUE(
      HostHasRegistryControlledDomain("https://example.mysite.appspot.com"));
}

TEST(CruxAdsUrlUtilInternalTest, HostDoesNotHaveRegistryControlledDomain) {
  // Act & Assert
  EXPECT_FALSE(HostHasRegistryControlledDomain("https://hello.unknown"));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldNotSupportInternalUrlWithChromeSchemeAndFooBarHost) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(GURL("chrome://foobar")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldSupportInternalUrlWithChromeSchemeAndGettingStartedHost) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportInternalUrl(GURL("chrome://getting-started")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldNotSupportInternalUrlWithChromeSchemeAndGettingStartedHostAndPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(GURL("chrome://getting-started/foo")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldSupportInternalUrlWithChromeSchemeAndWalletHost) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportInternalUrl(GURL("chrome://wallet")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldNotSupportInternalUrlWithChromeSchemeAndWalletHostAndPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(GURL("chrome://wallet/foo")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldNotSupportInternalUrlWithChromeSchemeAndWalletHostAndQuery) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(GURL("chrome://wallet?x=test")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldSupportInternalUrlWithChromeSchemeAndSyncHost) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportInternalUrl(GURL("chrome://sync")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldNotSupportInternalUrlWithChromeSchemeAndSyncHostAndPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(GURL("chrome://sync/foo")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldSupportInternalUrlWithChromeSchemeAndLeoAiHost) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportInternalUrl(GURL("chrome://leo-ai")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldNotSupportInternalUrlWithChromeSchemeAndLeoAiHostAndPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(GURL("chrome://leo-ai/foo")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldSupportInternalUrlWithChromeSchemeAndRewardsHost) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportInternalUrl(GURL("chrome://rewards")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldNotSupportInternalUrlWithChromeSchemeAndRewardsHostAndPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(GURL("chrome://rewards/foo")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldNotSupportInternalUrlWithChromeSchemeAndSettingsHost) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(GURL("chrome://settings")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldNotSupportInternalUrlWithChromeSchemeAndSettingsHostAndFooBarPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(GURL("chrome://settings/foobar")));
}

TEST(
    CruxAdsUrlUtilInternalTest,
    ShouldSupportInternalUrlWithChromeSchemeAndSettingsHostAndSearchEnginesPath) {
  // Act & Assert
  EXPECT_TRUE(
      ShouldSupportInternalUrl(GURL("chrome://settings/searchEngines")));
}

TEST(
    CruxAdsUrlUtilInternalTest,
    ShouldSupportInternalUrlWithChromeSchemeAndSettingsHostAndSearchEnginesDefaultSearchPath) {
  // Act & Assert
  EXPECT_TRUE(
      ShouldSupportInternalUrl(GURL("chrome://settings/search/defaultSearch")));
}

TEST(
    CruxAdsUrlUtilInternalTest,
    ShouldSupportInternalUrlWithChromeSchemeAndSettingsHostSearchEnginesPathAndSearchQuery) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportInternalUrl(
      GURL("chrome://settings/searchEngines?search=foobar")));
}

TEST(
    CruxAdsUrlUtilInternalTest,
    ShouldNotSupportInternalUrlWithChromeSchemeAndSettingsHostSearchEnginesPathAndMultipleSearchQueries) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(
      GURL("chrome://settings/searchEngines?search=foo&bar=baz")));
}

TEST(
    CruxAdsUrlUtilInternalTest,
    ShouldNotSupportInternalUrlWithChromeSchemeAndSettingsHostSearchEnginesPathAndInvalidQuery) {
  // Act & Assert
  EXPECT_FALSE(
      ShouldSupportInternalUrl(GURL("chrome://settings/searchEngines?search")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldSupportInternalUrlWithChromeSchemeAndSettingsHostAndSearchPath) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportInternalUrl(GURL("chrome://settings/search")));
}

TEST(
    CruxAdsUrlUtilInternalTest,
    ShouldSupportInternalUrlWithChromeSchemeAndSettingsHostSearchPathAndSearchQuery) {
  // Act & Assert
  EXPECT_TRUE(
      ShouldSupportInternalUrl(GURL("chrome://settings/search?search=foobar")));
}

TEST(
    CruxAdsUrlUtilInternalTest,
    ShouldNotSupportInternalUrlWithChromeSchemeAndSettingsHostSearchPathAndMultipleSearchQueries) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(
      GURL("chrome://settings/search?search=foo&bar=baz")));
}

TEST(
    CruxAdsUrlUtilInternalTest,
    ShouldNotSupportInternalUrlWithChromeSchemeAndSettingsHostSearchPathAndInvalidQuery) {
  // Act & Assert
  EXPECT_FALSE(
      ShouldSupportInternalUrl(GURL("chrome://settings/search?search")));
}

TEST(CruxAdsUrlUtilInternalTest,
     ShouldNotSupportInternalUrlWithChromeSchemeAndSettingsHostAndQuery) {
  // Act & Assert
  EXPECT_FALSE(
      ShouldSupportInternalUrl(GURL("chrome://settings/?search=foobar")));
}

TEST(
    CruxAdsUrlUtilInternalTest,
    ShouldNotSupportInternalUrlWithChromeSchemeAndSettingsHostAndInvalidQuery) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportInternalUrl(GURL("chrome://settings/?search")));
}

TEST(CruxAdsUrlUtilInternalTest, ShouldNotSupportMalformedUrl) {
  // Act & Assert
  EXPECT_FALSE(
      ShouldSupportInternalUrl(GURL("http://foobar.com/chrome://wallet")));
}

}  // namespace crux_ads::internal
