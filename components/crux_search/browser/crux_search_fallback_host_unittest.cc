/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_search/browser/crux_search_fallback_host.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"

namespace crux_search {

TEST(CruxSearchFallbackHost, GetBackupResultURL) {
  GURL base_url("https://www.google.com/search/");
  ASSERT_EQ(CruxSearchFallbackHost::GetBackupResultURL(base_url, "test", "en",
                                                        "ca", "32,32", true, 0),
            GURL("https://www.google.com/search/"
                 "?q=test&hl=en&gl=ca&safe=active"));
}

TEST(CruxSearchFallbackHost, GetBackupResultURLNoLang) {
  GURL base_url("https://www.google.com/search/");
  ASSERT_EQ(CruxSearchFallbackHost::GetBackupResultURL(base_url, "test", "",
                                                        "ca", "32,32", true, 0),
            GURL("https://www.google.com/search/?q=test&gl=ca&safe=active"));
}

TEST(CruxSearchFallbackHost, GetBackupResultURLNoCountry) {
  GURL base_url("https://www.google.com/search/");
  ASSERT_EQ(CruxSearchFallbackHost::GetBackupResultURL(base_url, "test", "en",
                                                        "", "32,32", true, 0),
            GURL("https://www.google.com/search/?q=test&hl=en&safe=active"));
}

TEST(CruxSearchFallbackHost, GetBackupResultURLNoFilter) {
  GURL base_url("https://www.google.com/search/");
  ASSERT_EQ(CruxSearchFallbackHost::GetBackupResultURL(
                base_url, "test", "en", "ca", "32,32", false, 0),
            GURL("https://www.google.com/search/?q=test&hl=en&gl=ca"));
}

TEST(CruxSearchFallbackHost, GetBackupResultURLMinimal) {
  GURL base_url("https://www.google.com/search/");
  ASSERT_EQ(CruxSearchFallbackHost::GetBackupResultURL(base_url, "test", "",
                                                        "", "", false, 0),
            GURL("https://www.google.com/search/?q=test"));
}

TEST(CruxSearchFallbackHost, GetBackupResultURLPageIndex) {
  GURL base_url("https://www.google.com/search/");
  ASSERT_EQ(CruxSearchFallbackHost::GetBackupResultURL(
                base_url, "test", "en", "ca", "32,32", false, 30),
            GURL("https://www.google.com/search/?q=test&start=30&hl=en&gl=ca"));
}

}  // namespace crux_search
