/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/feature_list.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/components/ntp_background_images/browser/features.h"
#include "crux/components/p3a/p3a_service.h"
#include "crux/components/p3a/pref_names.h"
#include "components/bookmarks/browser/bookmark_utils.h"
#include "components/bookmarks/common/bookmark_bar_visibility_state.h"
#include "components/bookmarks/common/bookmark_pref_names.h"
#include "components/prefs/testing_pref_service.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace {

TEST(CruxBrowserDefaultsTest, NtpTakeoverWallpaperFeatureDisabled) {
  EXPECT_FALSE(base::FeatureList::IsEnabled(
      ntp_background_images::features::kCruxNTPNewTabTakeoverWallpaper));
}

TEST(CruxBrowserDefaultsTest, BookmarkBarAlwaysHiddenByDefault) {
  sync_preferences::TestingPrefServiceSyncable prefs;
  bookmarks::RegisterProfilePrefs(prefs.registry());

  EXPECT_EQ(
      prefs.GetInteger(bookmarks::prefs::kBookmarkBarVisibilityState),
      static_cast<int>(bookmarks::BookmarkBarVisibilityState::kAlwaysHide));
}

TEST(CruxBrowserDefaultsTest, TelemetryP3ADisabledByDefault) {
  TestingPrefServiceSimple local_state;
  p3a::P3AService::RegisterPrefs(local_state.registry(), /*first_run=*/false);

  EXPECT_FALSE(local_state.GetBoolean(p3a::kP3AEnabled));
  EXPECT_TRUE(local_state.GetBoolean(p3a::kP3ANoticeAcknowledged));
}

TEST(CruxBrowserDefaultsTest, ZenTabPrefsDefaults) {
  TestingPrefServiceSimple prefs;
  crux_tabs::RegisterCruxProfilePrefs(prefs.registry());
  TestingPrefServiceSimple local_state;
  crux_tabs::RegisterLocalStatePrefs(local_state.registry());

  EXPECT_EQ(prefs.GetInteger(crux_tabs::kCruxTabMode),
            static_cast<int>(crux_tabs::CruxTabMode::kCruxVertical));
  EXPECT_EQ(prefs.GetInteger(crux_tabs::kTabHoverMode),
            crux_tabs::TabHoverMode::TOOLTIP);
  EXPECT_TRUE(prefs.GetBoolean(crux_tabs::kVerticalTabsEnabled));
  EXPECT_TRUE(prefs.GetBoolean(crux_tabs::kVerticalTabsCollapsed));
  EXPECT_FALSE(prefs.GetBoolean(crux_tabs::kVerticalTabsShowTitleOnWindow));
  EXPECT_EQ(prefs.GetInteger(crux_tabs::kVerticalTabsExpandedWidth), 200);
  EXPECT_TRUE(prefs.GetBoolean(crux_tabs::kSharedPinnedTab));
  EXPECT_FALSE(local_state.GetBoolean(crux_tabs::kCompactHorizontalTabs));
}

}  // namespace
