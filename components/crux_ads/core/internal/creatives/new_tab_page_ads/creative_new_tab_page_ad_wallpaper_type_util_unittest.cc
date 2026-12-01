/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/creatives/new_tab_page_ads/creative_new_tab_page_ad_wallpaper_type_util.h"

#include "crux/components/crux_ads/core/internal/creatives/new_tab_page_ads/creative_new_tab_page_ad_wallpaper_type.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsCreativeNewTabPageAdWallpaperTypeUtilTest,
     StringToCreativeNewTabPageAdImageWallpaperType) {
  // Act & Assert
  EXPECT_EQ(CreativeNewTabPageAdWallpaperType::kImage,
            ToCreativeNewTabPageAdWallpaperType("image"));
}

TEST(CruxAdsCreativeNewTabPageAdWallpaperTypeUtilTest,
     StringToCreativeNewTabPageAdWallpaperType) {
  // Act & Assert
  EXPECT_EQ(CreativeNewTabPageAdWallpaperType::kRichMedia,
            ToCreativeNewTabPageAdWallpaperType("richMedia"));
}

TEST(CruxAdsCreativeNewTabPageAdWallpaperTypeUtilTest,
     CreativeNewTabPageAdImageWallpaperTypeToString) {
  // Act & Assert
  EXPECT_EQ("image", ToString(CreativeNewTabPageAdWallpaperType::kImage));
}

TEST(CruxAdsCreativeNewTabPageAdWallpaperTypeUtilTest,
     CreativeNewTabPageAdRichMediaWallpaperTypeToString) {
  // Act & Assert
  EXPECT_EQ("richMedia",
            ToString(CreativeNewTabPageAdWallpaperType::kRichMedia));
}

}  // namespace crux_ads
