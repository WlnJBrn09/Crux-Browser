/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/public/ad_units/search_result_ad/search_result_ad_url_util.h"

#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsSearchResultAdUrlUtilTest,
     IsSearchResultAdRedirectUrlForProductionHost) {
  // Act & Assert
  EXPECT_TRUE(IsSearchResultAdRedirectUrl(
      GURL("https://search.brave.com/a/redirect?placement_id=1")));
}

TEST(CruxAdsSearchResultAdUrlUtilTest,
     IsSearchResultAdRedirectUrlForStagingHost) {
  // Act & Assert
  EXPECT_TRUE(IsSearchResultAdRedirectUrl(
      GURL("https://search.bravesoftware.com/a/redirect?placement_id=1")));
}

TEST(CruxAdsSearchResultAdUrlUtilTest,
     IsSearchResultAdRedirectUrlWithoutQuery) {
  // Act & Assert
  EXPECT_TRUE(
      IsSearchResultAdRedirectUrl(GURL("https://search.brave.com/a/redirect")));
}

TEST(CruxAdsSearchResultAdUrlUtilTest,
     IsNotSearchResultAdClickRedirectUrlForInvalidUrl) {
  // Act & Assert
  EXPECT_FALSE(IsSearchResultAdRedirectUrl(GURL("")));
  EXPECT_FALSE(IsSearchResultAdRedirectUrl(GURL("not a url")));
}

TEST(CruxAdsSearchResultAdUrlUtilTest,
     IsNotSearchResultAdClickRedirectUrlForNonHttpsScheme) {
  // Act & Assert
  EXPECT_FALSE(IsSearchResultAdRedirectUrl(
      GURL("http://search.brave.com/a/redirect?placement_id=1")));
  EXPECT_FALSE(IsSearchResultAdRedirectUrl(
      GURL("http://search.bravesoftware.com/a/redirect?placement_id=1")));
}

TEST(CruxAdsSearchResultAdUrlUtilTest,
     IsNotSearchResultAdClickRedirectUrlForWrongPath) {
  // Act & Assert
  EXPECT_FALSE(IsSearchResultAdRedirectUrl(
      GURL("https://search.brave.com/search?q=foo")));
  EXPECT_FALSE(IsSearchResultAdRedirectUrl(
      GURL("https://search.bravesoftware.com/search?q=foo")));
}

TEST(CruxAdsSearchResultAdUrlUtilTest,
     IsNotSearchResultAdClickRedirectUrlForNonCruxSearchHost) {
  // Act & Assert
  EXPECT_FALSE(IsSearchResultAdRedirectUrl(
      GURL("https://example.com/a/redirect?placement_id=1")));
}

}  // namespace crux_ads
