/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_attention/user_activity/page_transition_util.h"

#include "testing/gtest/include/gtest/gtest.h"
#include "ui/base/page_transition_types.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsPageTransitionUtilTest, ToUserActivityClickedLinkEventType) {
  // Act & Assert
  EXPECT_EQ(UserActivityEventType::kClickedLink,
            ToUserActivityEventType(ui::PageTransition::PAGE_TRANSITION_LINK));
}

TEST(CruxAdsPageTransitionUtilTest, ToUserActivityTypedUrlEventType) {
  // Act & Assert
  EXPECT_EQ(UserActivityEventType::kTypedUrl,
            ToUserActivityEventType(ui::PageTransition::PAGE_TRANSITION_TYPED));
}

TEST(CruxAdsPageTransitionUtilTest, ToUserActivityClickedBookmarkEventType) {
  // Act & Assert
  EXPECT_EQ(UserActivityEventType::kClickedBookmark,
            ToUserActivityEventType(
                ui::PageTransition::PAGE_TRANSITION_AUTO_BOOKMARK));
}

TEST(CruxAdsPageTransitionUtilTest,
     ToUserActivityTypedAndSelectedNonUrlEventType) {
  // Act & Assert
  EXPECT_EQ(
      UserActivityEventType::kTypedAndSelectedNonUrl,
      ToUserActivityEventType(ui::PageTransition::PAGE_TRANSITION_GENERATED));
}

TEST(CruxAdsPageTransitionUtilTest, ToUserActivitySubmittedFormEventType) {
  // Act & Assert
  EXPECT_EQ(
      UserActivityEventType::kSubmittedForm,
      ToUserActivityEventType(ui::PageTransition::PAGE_TRANSITION_FORM_SUBMIT));
}

TEST(CruxAdsPageTransitionUtilTest,
     ToUserActivityClickedReloadButtonEventType) {
  // Act & Assert
  EXPECT_EQ(
      UserActivityEventType::kClickedReloadButton,
      ToUserActivityEventType(ui::PageTransition::PAGE_TRANSITION_RELOAD));
}

TEST(CruxAdsPageTransitionUtilTest,
     ToUserActivityTypedKeywordOtherThanDefaultSearchProviderEventType) {
  // Act & Assert
  EXPECT_EQ(
      UserActivityEventType::kTypedKeywordOtherThanDefaultSearchProvider,
      ToUserActivityEventType(ui::PageTransition::PAGE_TRANSITION_KEYWORD));
}

TEST(CruxAdsPageTransitionUtilTest, ToUserActivityGeneratedKeywordEventType) {
  // Act & Assert
  EXPECT_EQ(UserActivityEventType::kGeneratedKeyword,
            ToUserActivityEventType(
                ui::PageTransition::PAGE_TRANSITION_KEYWORD_GENERATED));
}

}  // namespace crux_ads
