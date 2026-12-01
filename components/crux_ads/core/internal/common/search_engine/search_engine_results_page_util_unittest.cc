/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/search_engine/search_engine_results_page_util.h"

#include "crux/components/crux_ads/core/internal/common/search_engine/test/search_engine_results_page_test_constants.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsSearchEngineResultsPageUtilTest, IsSearchEngineResultsPage) {
  // Act & Assert
  for (const auto& url : test::GetSearchEngineResultsPageUrls()) {
    EXPECT_TRUE(IsSearchEngineResultsPage(url));
  }
}

TEST(CruxAdsSearchEngineResultsPageUtilTest, IsNotSearchEngineResultsPage) {
  // Act & Assert
  EXPECT_FALSE(IsSearchEngineResultsPage(GURL("https://brave.com/")));
}

TEST(CruxAdsSearchEngineResultsPageUtilTest,
     IsNotSearchEngineResultsPageWithInvalidUrl) {
  // Act & Assert
  EXPECT_FALSE(IsSearchEngineResultsPage(GURL("INVALID")));
}

TEST(CruxAdsSearchEngineResultsPageUtilTest, ExtractSearchTermQueryValue) {
  // Act & Assert
  for (const auto& url : test::GetSearchEngineResultsPageUrls()) {
    if (std::optional<std::string> search_term_query_value =
            ExtractSearchTermQueryValue(url)) {
      EXPECT_EQ("foobar", search_term_query_value);
    }
  }
}

TEST(CruxAdsSearchEngineResultsPageUtilTest,
     FailToExtractSearchTermQueryValueFromUrlWithMissingQuery) {
  // Act & Assert
  EXPECT_FALSE(ExtractSearchTermQueryValue(GURL("https://google.com/")));
}

TEST(CruxAdsSearchEngineResultsPageUtilTest,
     FailToExtractSearchTermQueryValueFromInvalidUrl) {
  // Act & Assert
  EXPECT_FALSE(ExtractSearchTermQueryValue(GURL("INVALID")));
}

}  // namespace crux_ads
