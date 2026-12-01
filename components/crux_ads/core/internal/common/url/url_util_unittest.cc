/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/public/common/url/url_util.h"

#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsUrlUtilTest, GetUrlExcludingQuery) {
  // Act & Assert
  EXPECT_EQ(GURL("https://foo.com/bar"),
            GetUrlExcludingQuery(GURL("https://foo.com/bar?baz=qux")));
}

TEST(CruxAdsUrlUtilTest, GetUrlExcludingQueryWhenNoQueryNameAndValue) {
  // Act & Assert
  EXPECT_EQ(GURL("https://foo.com/bar"),
            GetUrlExcludingQuery(GURL("https://foo.com/bar?")));
}

TEST(CruxAdsUrlUtilTest, GetUrlExcludingQueryWhenNoQuery) {
  // Act & Assert
  EXPECT_EQ(GURL("https://foo.com/bar"),
            GetUrlExcludingQuery(GURL("https://foo.com/bar")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportInvalidUrl) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("some random string")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("//*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("://*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("*://*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("*****")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://?.com")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://?.google.com")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportUrlWithNonHttpsScheme) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("*://www.example.com/*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("http://www.example.com/*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("ftp://www.example.com/*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL(
      "ipfs://bafybeigi77rim3p5tw3upw2ca4ep5ng7uaarvrz46zidd2ai6cjh46yxoy/")));
  EXPECT_FALSE(ShouldSupportUrl(GURL(
      "ipfs://bafybeigi77rim3p5tw3upw2ca4ep5ng7uaarvrz46zidd2ai6cjh46yxoy/")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("javascript:alert(1)")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("data:text/html,<h1>hello</h1>")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportUrlWithPortNumber) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://www.brave.com:1234/thank-you*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://www.brave.com:1234*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://brave.com:*/x")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://brave.com:*")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportIpAddress) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://1.2.3.4/thank-you*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://192.168.0.0/*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://192.*.*.*/x")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://[::1]/thankyou")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://030000001017/")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://0xc000020f/")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportUrlWithUsernameOrPassword) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://user:pwd@brave.com/thank-you*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://user@brave.com:1234*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://*@brave.com/x")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://user:*@brave.com/y")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportUrlWithWildcardInEtldPlus1) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://www.google.co.*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://www.google.*.uk")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://www.*.co.uk")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://www.google.co.uk*")));
  EXPECT_FALSE(
      ShouldSupportUrl(GURL("https://www.comparecredit.com*/secure*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://www.sophos.com*thank-you*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://*.security/*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://*.appspot.com/*")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportLocalUrl) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://localhost/*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://example.local/*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://*.example.local/*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://*.local/*")));
  EXPECT_FALSE(ShouldSupportUrl(GURL("https://localhost*/")));
}

TEST(CruxAdsUrlUtilTest, ShouldSupportUrl) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportUrl(GURL("https://*.google.co.uk")));
  EXPECT_TRUE(ShouldSupportUrl(GURL("https://www.google.co.uk/*")));
  EXPECT_TRUE(
      ShouldSupportUrl(GURL("https://dashboard.0x.org/create-account/"
                            "verification-sent?tx-relay-crux*")));
  EXPECT_TRUE(
      ShouldSupportUrl(GURL("https://www.app.apxlending.com/verify_email*")));
  EXPECT_TRUE(ShouldSupportUrl(GURL("https://bonkmark.com/*/#send")));
  EXPECT_TRUE(ShouldSupportUrl(GURL("https://account.brave.com/account/*")));
  EXPECT_TRUE(ShouldSupportUrl(GURL("https://www.cube.exchange/*step=5*")));
  EXPECT_TRUE(ShouldSupportUrl(GURL(
      "https://play.google.com/store/apps/details?id=com.musclewiki.macro*")));
  EXPECT_TRUE(ShouldSupportUrl(
      GURL("https://mail.proton.me/u/*/inbox?welcome=true&ref=*")));
  EXPECT_TRUE(ShouldSupportUrl(GURL("https://sheets.new/*")));
  EXPECT_TRUE(ShouldSupportUrl(GURL("https://*.hello.security/*")));
  EXPECT_TRUE(ShouldSupportUrl(GURL("https://mysite.appspot.com/*")));
  EXPECT_TRUE(ShouldSupportUrl(GURL("https://my.site.developer.app/*")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportCruxSchemeWithFooBarHostName) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("chrome://foobar")));
}

TEST(CruxAdsUrlUtilTest, ShouldSupportCruxSchemeWithGettingStartedHostName) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportUrl(GURL("chrome://getting-started")));
}

TEST(CruxAdsUrlUtilTest,
     ShouldNotSupportCruxSchemeWithGettingStartedHostNameAndPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("chrome://getting-started/foo")));
}

TEST(CruxAdsUrlUtilTest, ShouldSupportCruxSchemeWithWalletHostName) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportUrl(GURL("chrome://wallet")));
}

TEST(CruxAdsUrlUtilTest,
     ShouldNotSupportCruxSchemeWithWalletHostNameAndPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("chrome://wallet/foo")));
}

TEST(CruxAdsUrlUtilTest, ShouldSupportCruxSchemeWithSyncHostName) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportUrl(GURL("chrome://sync")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportCruxSchemeWithSyncHostNameAndPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("chrome://sync/foo")));
}

TEST(CruxAdsUrlUtilTest, ShouldSupportCruxSchemeWithRewardsHostName) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportUrl(GURL("chrome://rewards")));
}

TEST(CruxAdsUrlUtilTest,
     ShouldNotSupportCruxSchemeWithRewardsHostNameAndPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("chrome://rewards/foo")));
}

TEST(CruxAdsUrlUtilTest, ShouldSupportCruxSchemeWithLeoAiHostName) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportUrl(GURL("chrome://leo-ai")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportCruxSchemeWithLeoAiHostNameAndPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("chrome://leo-ai/foo")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportCruxSchemeWithSettingsHostName) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("chrome://settings")));
}

TEST(CruxAdsUrlUtilTest,
     ShouldNotSupportCruxSchemeWithSettingsHostNameAndFooBarPath) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("chrome://settings/foobar")));
}

TEST(CruxAdsUrlUtilTest,
     ShouldSupportCruxSchemeWithSettingsHostNameAndSearchEnginesPath) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportUrl(GURL("chrome://settings/searchEngines")));
}

TEST(
    CruxAdsUrlUtilTest,
    ShouldSupportCruxSchemeWithSettingsHostNameSearchEnginesPathAndSearchQuery) {
  // Act & Assert
  EXPECT_TRUE(
      ShouldSupportUrl(GURL("chrome://settings/searchEngines?search=foobar")));
}

TEST(
    CruxAdsUrlUtilTest,
    ShouldNotSupportCruxSchemeWithSettingsHostNameSearchEnginesPathAndMultipleSearchQueries) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(
      GURL("chrome://settings/searchEngines?search=foo&bar=baz")));
}

TEST(
    CruxAdsUrlUtilTest,
    ShouldNotSupportCruxSchemeWithSettingsHostNameSearchEnginesPathAndInvalidQuery) {
  // Act & Assert
  EXPECT_FALSE(
      ShouldSupportUrl(GURL("chrome://settings/searchEngines?search")));
}

TEST(CruxAdsUrlUtilTest,
     ShouldSupportCruxSchemeWithSettingsHostNameAndSearchPath) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportUrl(GURL("chrome://settings/search")));
}

TEST(CruxAdsUrlUtilTest,
     ShouldSupportCruxSchemeWithSettingsHostNameSearchPathAndSearchQuery) {
  // Act & Assert
  EXPECT_TRUE(ShouldSupportUrl(GURL("chrome://settings/search?search=foobar")));
}

TEST(
    CruxAdsUrlUtilTest,
    ShouldNotSupportCruxSchemeWithSettingsHostNameSearchPathAndMultipleSearchQueries) {
  // Act & Assert
  EXPECT_FALSE(
      ShouldSupportUrl(GURL("chrome://settings/search?search=foo&bar=baz")));
}

TEST(CruxAdsUrlUtilTest,
     ShouldNotSupportCruxSchemeWithSettingsHostNameSearchPathAndInvalidQuery) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("chrome://settings/search?search")));
}

TEST(CruxAdsUrlUtilTest,
     ShouldNotSupportCruxSchemeWithSettingsHostNameAndQuery) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("chrome://settings/?search=foobar")));
}

TEST(CruxAdsUrlUtilTest,
     ShouldNotSupportCruxSchemeWithSettingsHostNameAndInvalidQuery) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("chrome://settings/?search")));
}

TEST(CruxAdsUrlUtilTest, ShouldNotSupportMalformedUrl) {
  // Act & Assert
  EXPECT_FALSE(ShouldSupportUrl(GURL("http://foobar.com/chrome://wallet")));
}

TEST(CruxAdsUrlUtilTest, UrlMatchesPatternWithNoWildcards) {
  // Act & Assert
  EXPECT_TRUE(MatchUrlPattern(GURL("https://www.foo.com/"),
                              /*pattern=*/"https://www.foo.com/"));
}

TEST(CruxAdsUrlUtilTest, UrlWithPathMatchesPatternWithNoWildcards) {
  // Act & Assert
  EXPECT_TRUE(MatchUrlPattern(GURL("https://www.foo.com/bar"),
                              /*pattern=*/"https://www.foo.com/bar"));
}

TEST(CruxAdsUrlUtilTest, UrlDoesNotMatchPattern) {
  // Act & Assert
  EXPECT_FALSE(
      MatchUrlPattern(GURL("https://www.foo.com/"), /*pattern=*/"www.foo.com"));
}

TEST(CruxAdsUrlUtilTest, UrlMatchesPatternWithQuery) {
  // Act & Assert
  EXPECT_TRUE(
      MatchUrlPattern(GURL("https://dashboard.0x.org/create-account/"
                           "verification-sent?tx-relay-crux-browser"),
                      /*pattern=*/"https://dashboard.0x.org/create-account/"
                                  "verification-sent?tx-relay-crux*"));
}

TEST(CruxAdsUrlUtilTest, UrlDoesNotMatchPatternWithQuery) {
  // Act & Assert
  EXPECT_FALSE(
      MatchUrlPattern(GURL("https://dashboard.0x.org/create-account/"
                           "verification-sent-tx-relay-crux-browser"),
                      /*pattern=*/"https://dashboard.0x.org/create-account/"
                                  "verification-sent?tx-relay-crux*"));
}

TEST(CruxAdsUrlUtilTest, UrlDoesNotMatchPatternWithMissingEmptyPath) {
  // Act & Assert
  EXPECT_FALSE(MatchUrlPattern(GURL("https://www.foo.com/"),
                               /*pattern=*/"https://www.foo.com"));
}

TEST(CruxAdsUrlUtilTest, UrlMatchesEndWildcardPattern) {
  // Act & Assert
  EXPECT_TRUE(MatchUrlPattern(GURL("https://www.foo.com/bar?key=test"),
                              /*pattern=*/"https://www.foo.com/bar*"));
}

TEST(CruxAdsUrlUtilTest, UrlMatchesMidWildcardPattern) {
  // Act & Assert
  EXPECT_TRUE(MatchUrlPattern(GURL("https://www.foo.com/woo-bar-hoo"),
                              /*pattern=*/"https://www.foo.com/woo*hoo"));
}

TEST(CruxAdsUrlUtilTest, UrlDoesNotMatchMidWildcardPattern) {
  // Act & Assert
  EXPECT_FALSE(MatchUrlPattern(GURL("https://www.foo.com/woo"),
                               /*pattern=*/"https://www.foo.com/woo*hoo"));
}

TEST(CruxAdsUrlUtilTest, SameDomainOrHost) {
  // Act & Assert
  EXPECT_TRUE(SameDomainOrHost(GURL("https://foo.com?bar=test"),
                               GURL("https://subdomain.foo.com/bar")));
}

TEST(CruxAdsUrlUtilTest, NotSameDomainOrHost) {
  // Act & Assert
  EXPECT_FALSE(SameDomainOrHost(GURL("https://foo.com?bar=test"),
                                GURL("https://subdomain.bar.com/foo")));
}

TEST(CruxAdsUrlUtilTest, SameDomainOrHostForUrlWithNoSubdomain) {
  // Act & Assert
  EXPECT_TRUE(SameDomainOrHost(GURL("https://foo.com?bar=test"),
                               GURL("https://foo.com/bar")));
}

TEST(CruxAdsUrlUtilTest, NotSameDomainOrHostForUrlWithNoSubdomain) {
  // Act & Assert
  EXPECT_FALSE(SameDomainOrHost(GURL("https://foo.com?bar=test"),
                                GURL("https://bar.com/foo")));
}

TEST(CruxAdsUrlUtilTest, SameDomainOrHostForUrlWithRef) {
  // Act & Assert
  EXPECT_TRUE(SameDomainOrHost(GURL("https://foo.com?bar=test#ref"),
                               GURL("https://foo.com/bar")));
}

TEST(CruxAdsUrlUtilTest, NotSameDomainOrHostForUrlWithRef) {
  // Act & Assert
  EXPECT_FALSE(SameDomainOrHost(GURL("https://foo.com?bar=test#ref"),
                                GURL("https://bar.com/foo")));
}

TEST(CruxAdsUrlUtilTest, DomainOrHostExists) {
  // Arrange
  const std::vector<GURL> urls = {GURL("https://foo.com"),
                                  GURL("https://bar.com")};

  // Act & Assert
  EXPECT_TRUE(DomainOrHostExists(urls, GURL("https://bar.com/foo")));
}

TEST(CruxAdsUrlUtilTest, DomainOrHostDoesNotExist) {
  // Arrange
  const std::vector<GURL> urls = {GURL("https://foo.com"),
                                  GURL("https://bar.com")};

  // Act & Assert
  EXPECT_FALSE(DomainOrHostExists(urls, GURL("https://baz.com/qux")));
}

}  // namespace crux_ads
