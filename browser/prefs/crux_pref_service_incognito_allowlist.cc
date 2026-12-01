/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/prefs/crux_pref_service_incognito_allowlist.h"

#include <array>

#include "base/containers/span.h"
#include "base/strings/cstring_view.h"
#include "crux/browser/ui/bookmark/crux_bookmark_prefs.h"
#include "crux/components/ai_chat/core/common/pref_names.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "build/build_config.h"
#include "chrome/common/pref_names.h"

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/browser/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

namespace crux {

base::span<const base::cstring_view> GetCruxPersistentPrefNames() {
  static constexpr auto kAllowlist = std::to_array<base::cstring_view>({
      kCruxAutofillPrivateWindows,
#if !BUILDFLAG(IS_ANDROID)
#if BUILDFLAG(ENABLE_CRUX_WALLET)
      crux_wallet::kShowWalletIconOnToolbar,
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)
      kShowScreenshotButton,
      prefs::kSidePanelHorizontalAlignment,
      kTabMuteIndicatorNotClickable,
      crux_tabs::kVerticalTabsExpandedWidth,
      crux_tabs::kVerticalTabsEnabled,
      crux_tabs::kVerticalTabsCollapsed,
      crux_tabs::kVerticalTabsFloatingEnabled,
      crux_tabs::kVerticalTabsShowToggleButton,
      crux_tabs::kVerticalTabsShowTitleOnWindow,
      crux_tabs::kVerticalTabsOnRight,
      crux_tabs::kVerticalTabsShowScrollbar,
      crux_tabs::kSharedPinnedTab,
      crux_tabs::kTreeTabsEnabled,
      crux_tabs::kAlwaysHideTabCloseButton,
      crux_tabs::kMiddleClickCloseTabEnabled,
      crux_tabs::kTabMinWidthMode,
      crux_tabs::kScrollableHorizontalTabStrip,
      crux_tabs::kShowHorizontalTabScrollButtons,
#endif
      ai_chat::prefs::kLastAcceptedDisclaimer,
      ai_chat::prefs::kCruxChatAutocompleteProviderEnabled,
      crux::bookmarks::prefs::kShowAllBookmarksButton,
  });

  return kAllowlist;
}

}  // namespace crux
