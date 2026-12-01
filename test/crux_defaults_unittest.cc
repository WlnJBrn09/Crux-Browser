/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/feature_list.h"
#include "crux/browser/crux_stats/buildflags.h"
#include "crux/browser/themes/crux_dark_mode_utils.h"
#include "crux/browser/ui/color/color_palette.h"
#include "crux/browser/ui/crux_mouse/crux_mouse_prefs.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_education/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_talk/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/ipfs/buildflags/buildflags.h"
#include "crux/components/local_ai/buildflags/buildflags.h"
#include "crux/components/ntp_background_images/common/pref_names.h"
#include "crux/components/ntp_background_images/common/view_counter_pref_registry.h"
#include "crux/components/skus/common/features.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "components/bookmarks/common/bookmark_bar_visibility_state.h"
#include "components/pref_registry/pref_registry_syncable.h"
#include "components/prefs/pref_store.h"
#include "components/prefs/testing_pref_service.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "third_party/skia/include/core/SkColor.h"

namespace {

// Compile-time enforcement: Crux Browser must never compile with bloat
// features enabled (guards against GN arg overrides).
static_assert(!BUILDFLAG(ENABLE_CRUX_REWARDS));
static_assert(!BUILDFLAG(ENABLE_CRUX_ADS));
static_assert(!BUILDFLAG(ENABLE_CRUX_WALLET));
static_assert(!BUILDFLAG(ENABLE_AI_CHAT));
static_assert(!BUILDFLAG(ENABLE_LOCAL_AI));
static_assert(!BUILDFLAG(ENABLE_CRUX_NEWS));
static_assert(!BUILDFLAG(ENABLE_CRUX_TALK));
static_assert(!BUILDFLAG(ENABLE_CRUX_VPN));
static_assert(!BUILDFLAG(ENABLE_CRUX_VPN_V1));
static_assert(!BUILDFLAG(ENABLE_CRUX_VPN_V2));
static_assert(!BUILDFLAG(ENABLE_CRUX_EDUCATION));
static_assert(!BUILDFLAG(ENABLE_TOR));
static_assert(!BUILDFLAG(ENABLE_CRUX_STATS_UPDATER));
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
  dark_mode::RegisterCruxDarkModeLocalStatePrefs(local_state.registry());

  EXPECT_EQ(
      local_state.GetInteger(kCruxDarkMode),
      static_cast<int>(dark_mode::CruxDarkModeType::CRUX_DARK_MODE_TYPE_DARK));
  EXPECT_EQ(kCruxNewTabBackgroundDark, SkColorSetRGB(0x0E, 0x0F, 0x11));
  EXPECT_EQ(kCruxNewTabBackgroundLight, SkColorSetRGB(0xF5, 0xF5, 0xF3));
}

TEST(CruxDefaultsTest, CruxTabModeEnumAndPrefConstants) {
  EXPECT_STREQ(crux_tabs::kCruxTabMode, "crux.tabs.crux_tab_mode");
  EXPECT_EQ(static_cast<int>(crux_tabs::CruxTabMode::kCruxVertical), 0);
  EXPECT_EQ(static_cast<int>(crux_tabs::CruxTabMode::kCruxHorizontal), 1);
  EXPECT_EQ(static_cast<int>(crux_tabs::CruxTabMode::kSafari), 2);
  EXPECT_EQ(static_cast<int>(crux_tabs::CruxTabMode::kClassic), 3);
  EXPECT_EQ(static_cast<int>(crux_tabs::CruxTabMode::kClassicVertical), 4);
  EXPECT_NE(bookmarks::BookmarkBarVisibilityState::kAlwaysHide,
            bookmarks::BookmarkBarVisibilityState::kOnlyShowOnNtp);
}

TEST(CruxDefaultsTest, CruxMouseDefaults) {
  sync_preferences::TestingPrefServiceSyncable prefs;
  crux_mouse::RegisterProfilePrefs(prefs.registry());

  EXPECT_TRUE(prefs.GetBoolean(crux_mouse::kEnabled));
  EXPECT_TRUE(prefs.GetBoolean(crux_mouse::kAccelerationEnabled));
  EXPECT_DOUBLE_EQ(prefs.GetDouble(crux_mouse::kBaseSpeed), 300.0);
  EXPECT_DOUBLE_EQ(prefs.GetDouble(crux_mouse::kMaxSpeed), 1600.0);
  EXPECT_TRUE(prefs.GetBoolean(crux_mouse::kArrowAccelerationEnabled));
  EXPECT_DOUBLE_EQ(prefs.GetDouble(crux_mouse::kArrowBaseSpeed), 1.0);
  EXPECT_DOUBLE_EQ(prefs.GetDouble(crux_mouse::kArrowMaxSpeed), 4.5);

  // Defaults are inside the sanitized ranges, so they reach the controller
  // and renderer unchanged.
  const crux_mouse::MotionSettings motion =
      crux_mouse::GetMotionSettings(prefs);
  EXPECT_DOUBLE_EQ(motion.base_speed, 300.0);
  EXPECT_DOUBLE_EQ(motion.max_speed, 1600.0);
  const crux_mouse::ArrowScrollSettings arrows =
      crux_mouse::GetArrowScrollSettings(prefs);
  EXPECT_DOUBLE_EQ(arrows.base_speed, 1.0);
  EXPECT_DOUBLE_EQ(arrows.max_speed, 4.5);

  // Out-of-range values written by hand are clamped, never trusted.
  prefs.SetDouble(crux_mouse::kBaseSpeed, 1e9);
  prefs.SetDouble(crux_mouse::kMaxSpeed, 1.0);
  const crux_mouse::MotionSettings clamped =
      crux_mouse::GetMotionSettings(prefs);
  EXPECT_DOUBLE_EQ(clamped.base_speed, crux_mouse::kMaxCursorSpeed);
  EXPECT_GE(clamped.max_speed, clamped.base_speed);
}

}  // namespace
