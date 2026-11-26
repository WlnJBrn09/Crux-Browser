/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/feature_list.h"
#include "brave/browser/brave_stats/buildflags.h"
#include "brave/browser/themes/brave_dark_mode_utils.h"
#include "brave/browser/ui/color/color_palette.h"
#include "brave/browser/ui/tabs/brave_tab_prefs.h"
#include "brave/components/ai_chat/core/common/buildflags/buildflags.h"
#include "brave/components/brave_ads/buildflags/buildflags.h"
#include "brave/components/brave_education/buildflags.h"
#include "brave/components/brave_news/common/buildflags/buildflags.h"
#include "brave/components/brave_rewards/core/buildflags/buildflags.h"
#include "brave/components/brave_talk/buildflags/buildflags.h"
#include "brave/components/brave_vpn/common/buildflags/buildflags.h"
#include "brave/components/brave_wallet/common/buildflags/buildflags.h"
#include "brave/components/constants/pref_names.h"
#include "brave/components/ipfs/buildflags/buildflags.h"
#include "brave/components/local_ai/buildflags/buildflags.h"
#include "brave/components/ntp_background_images/common/pref_names.h"
#include "brave/components/ntp_background_images/common/view_counter_pref_registry.h"
#include "brave/components/skus/common/features.h"
#include "brave/components/tor/buildflags/buildflags.h"
#include "brave/components/web_discovery/buildflags/buildflags.h"
#include "components/bookmarks/common/bookmark_bar_visibility_state.h"
#include "components/pref_registry/pref_registry_syncable.h"
#include "components/prefs/pref_store.h"
#include "components/prefs/testing_pref_service.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "third_party/skia/include/core/SkColor.h"

namespace {

// Compile-time enforcement: Crux Browser must never compile with bloat
// features enabled (guards against GN arg overrides).
static_assert(!BUILDFLAG(ENABLE_BRAVE_REWARDS));
static_assert(!BUILDFLAG(ENABLE_BRAVE_ADS));
static_assert(!BUILDFLAG(ENABLE_BRAVE_WALLET));
static_assert(!BUILDFLAG(ENABLE_AI_CHAT));
static_assert(!BUILDFLAG(ENABLE_LOCAL_AI));
static_assert(!BUILDFLAG(ENABLE_BRAVE_NEWS));
static_assert(!BUILDFLAG(ENABLE_BRAVE_TALK));
static_assert(!BUILDFLAG(ENABLE_BRAVE_VPN));
static_assert(!BUILDFLAG(ENABLE_BRAVE_VPN_V1));
static_assert(!BUILDFLAG(ENABLE_BRAVE_VPN_V2));
static_assert(!BUILDFLAG(ENABLE_BRAVE_EDUCATION));
static_assert(!BUILDFLAG(ENABLE_TOR));
static_assert(!BUILDFLAG(ENABLE_BRAVE_STATS_UPDATER));
static_assert(!BUILDFLAG(ENABLE_WEB_DISCOVERY));
static_assert(!BUILDFLAG(ENABLE_WEB_DISCOVERY_NATIVE));
static_assert(BUILDFLAG(DEPRECATE_IPFS));

TEST(CruxDefaultsTest, SkusFeatureDisabledByDefault) {
  EXPECT_FALSE(base::FeatureList::IsEnabled(skus::features::kSkusFeature));
}

TEST(CruxDefaultsTest, NtpTakeoverAndBackgroundImagesDisabledByDefault) {
  auto registry = base::MakeRefCounted<user_prefs::PrefRegistrySyncable>();
  ntp_background_images::RegisterProfilePrefs(registry.get());
  auto defaults = registry->defaults();

  const base::Value* value = nullptr;
  ASSERT_TRUE(defaults->GetValue(
      ntp_background_images::prefs::kNewTabTakeoverNotificationDismissed,
      &value));
  EXPECT_TRUE(value->GetBool());

  ASSERT_TRUE(defaults->GetValue(
      ntp_background_images::prefs::kNewTabPageShowBackgroundImage, &value));
  EXPECT_FALSE(value->GetBool());

  ASSERT_TRUE(defaults->GetValue(
      ntp_background_images::prefs::kNewTabTakeoverInfobarRemainingDisplayCount,
      &value));
  EXPECT_EQ(value->GetInt(), 0);

  ASSERT_TRUE(defaults->GetValue(
      ntp_background_images::prefs::
          kNewTabTakeoverDisclosureTooltipRemainingDisplayCount,
      &value));
  EXPECT_EQ(value->GetInt(), 0);
}

TEST(CruxDefaultsTest, ObsidianDarkModeAndPaletteDefaults) {
  TestingPrefServiceSimple local_state;
  dark_mode::RegisterBraveDarkModeLocalStatePrefs(local_state.registry());

  EXPECT_EQ(
      local_state.GetInteger(kBraveDarkMode),
      static_cast<int>(dark_mode::BraveDarkModeType::BRAVE_DARK_MODE_TYPE_DARK));
  EXPECT_EQ(kBraveNewTabBackgroundDark, SkColorSetRGB(0x0E, 0x0F, 0x11));
  EXPECT_EQ(kBraveNewTabBackgroundLight, SkColorSetRGB(0xF5, 0xF5, 0xF3));
}

TEST(CruxDefaultsTest, CruxTabModeEnumAndPrefConstants) {
  EXPECT_STREQ(brave_tabs::kCruxTabMode, "brave.tabs.crux_tab_mode");
  EXPECT_EQ(static_cast<int>(brave_tabs::CruxTabMode::kCruxVertical), 0);
  EXPECT_EQ(static_cast<int>(brave_tabs::CruxTabMode::kCruxHorizontal), 1);
  EXPECT_EQ(static_cast<int>(brave_tabs::CruxTabMode::kSafari), 2);
  EXPECT_EQ(static_cast<int>(brave_tabs::CruxTabMode::kClassic), 3);
  EXPECT_EQ(static_cast<int>(brave_tabs::CruxTabMode::kClassicVertical), 4);
  EXPECT_NE(bookmarks::BookmarkBarVisibilityState::kAlwaysHide,
            bookmarks::BookmarkBarVisibilityState::kOnlyShowOnNtp);
}

}  // namespace
