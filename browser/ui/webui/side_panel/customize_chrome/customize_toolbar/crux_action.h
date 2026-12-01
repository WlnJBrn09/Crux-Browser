// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_SIDE_PANEL_CUSTOMIZE_CHROME_CUSTOMIZE_TOOLBAR_CRUX_ACTION_H_
#define CRUX_BROWSER_UI_WEBUI_SIDE_PANEL_CUSTOMIZE_CHROME_CUSTOMIZE_TOOLBAR_CRUX_ACTION_H_

#include "base/containers/fixed_flat_map.h"
#include "crux/app/vector_icons/vector_icons.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/ai_chat/core/common/pref_names.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/vector_icons/vector_icons.h"
#include "chrome/app/vector_icons/vector_icons.h"
#include "chrome/browser/ui/webui/side_panel/customize_chrome/customize_toolbar/customize_toolbar.mojom.h"
#include "chrome/common/pref_names.h"
#include "components/grit/crux_components_strings.h"
#include "components/omnibox/browser/vector_icons.h"
#include "ui/gfx/vector_icon_types.h"

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/common/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_VPN)

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/components/crux_rewards/core/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/browser/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

namespace customize_chrome {

// This struct holds information about each Crux specific action that will be
// added to the toolbar customization list. Not only it contains the UI data,
// but also the pref name that controls the visibility of the action.
struct CruxAction {
  const side_panel::customize_chrome::mojom::ActionId id;
  const int display_name_resource_id;
  const side_panel::customize_chrome::mojom::ActionId anchor;
  const side_panel::customize_chrome::mojom::CategoryId category;
  const char* pref_name;
  // RAW_PTR_EXCLUSION: #global-scope
  RAW_PTR_EXCLUSION const gfx::VectorIcon& icon;
};

inline constexpr CruxAction kShowAddBookmarkButton = {
    .id = side_panel::customize_chrome::mojom::ActionId::kShowAddBookmarkButton,
    .display_name_resource_id = IDS_CUSTOMIZE_TOOLBAR_TOGGLE_BOOKMARK,
    .anchor = side_panel::customize_chrome::mojom::ActionId::kForward,
    .category = side_panel::customize_chrome::mojom::CategoryId::kNavigation,
    .pref_name = kShowBookmarksButton,
    .icon = kLeoBrowserBookmarkNormalIcon};

inline constexpr CruxAction kShowSidePanelAction = {
    .id = side_panel::customize_chrome::mojom::ActionId::kShowSidePanel,
    .display_name_resource_id = IDS_CUSTOMIZE_TOOLBAR_TOGGLE_SIDEBAR,
    .anchor =
        side_panel::customize_chrome::mojom::ActionId::kNewIncognitoWindow,
    .category = side_panel::customize_chrome::mojom::CategoryId::kNavigation,
    .pref_name = kShowSidePanelButton,
    .icon = kLeoBrowserSidebarRightIcon};

#if BUILDFLAG(ENABLE_CRUX_WALLET)
inline constexpr CruxAction kShowWalletAction = {
    .id = side_panel::customize_chrome::mojom::ActionId::kShowWallet,
    .display_name_resource_id = IDS_CUSTOMIZE_TOOLBAR_TOGGLE_WALLET,
    .anchor = side_panel::customize_chrome::mojom::ActionId::kTabSearch,
    .category = side_panel::customize_chrome::mojom::CategoryId::kNavigation,
    .pref_name = crux_wallet::kShowWalletIconOnToolbar,
    .icon = kLeoCryptoWalletsIcon};
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

#if BUILDFLAG(ENABLE_AI_CHAT)
inline constexpr CruxAction kShowAIChatAction = {
    .id = side_panel::customize_chrome::mojom::ActionId::kShowAIChat,
    .display_name_resource_id = IDS_CUSTOMIZE_TOOLBAR_TOGGLE_AI_CHAT,
    .anchor = side_panel::customize_chrome::mojom::ActionId::kTabSearch,
    .category = side_panel::customize_chrome::mojom::CategoryId::kNavigation,
    .pref_name = ai_chat::prefs::kCruxAIChatShowToolbarButton,
    .icon = kLeoLeoChatIcon};
#endif  // BUILDFLAG(ENABLE_AI_CHAT)

#if BUILDFLAG(ENABLE_CRUX_VPN)
inline constexpr CruxAction kShowVPNAction = {
    .id = side_panel::customize_chrome::mojom::ActionId::kShowVPN,
    .display_name_resource_id = IDS_CUSTOMIZE_TOOLBAR_TOGGLE_VPN,
    .anchor = side_panel::customize_chrome::mojom::ActionId::kTabSearch,
    .category = side_panel::customize_chrome::mojom::CategoryId::kNavigation,
    .pref_name = crux_vpn::prefs::kCruxVPNShowButton,
    .icon = kLeoProductVpnIcon};
#endif  // BUILDFLAG(ENABLE_CRUX_VPN)

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
inline constexpr CruxAction kShowReward = {
    .id = side_panel::customize_chrome::mojom::ActionId::kShowReward,
    .display_name_resource_id = IDS_CUSTOMIZE_TOOLBAR_TOGGLE_REWARD,
    .anchor = side_panel::customize_chrome::mojom::ActionId::
        kShowReward,  // assign id of itself to append to the end of the list
    .category = side_panel::customize_chrome::mojom::CategoryId::kAddressBar,
    .pref_name = crux_rewards::prefs::kShowLocationBarButton,
    .icon = kLeoProductBatOutlineIcon};
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

#if BUILDFLAG(ENABLE_CRUX_NEWS)
inline constexpr CruxAction kShowCruxNews = {
    .id = side_panel::customize_chrome::mojom::ActionId::kShowCruxNews,
    .display_name_resource_id = IDS_CUSTOMIZE_TOOLBAR_TOGGLE_CRUX_NEWS,
    .anchor = side_panel::customize_chrome::mojom::ActionId::
        kShowCruxNews,  // assign id of itself to append to the end of the list
    .category = side_panel::customize_chrome::mojom::CategoryId::kAddressBar,
    .pref_name = crux_news::prefs::kShouldShowToolbarButton,
    .icon = kLeoRssIcon};
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)

inline constexpr CruxAction kShowScreenshotAction = {
    .id = side_panel::customize_chrome::mojom::ActionId::kShowScreenshot,
    .display_name_resource_id = IDS_CUSTOMIZE_TOOLBAR_TOGGLE_SCREENSHOT,
    .anchor = side_panel::customize_chrome::mojom::ActionId::kTabSearch,
    .category = side_panel::customize_chrome::mojom::CategoryId::kNavigation,
    .pref_name = kShowScreenshotButton,
    .icon = kLeoScreenshotIcon};

inline constexpr CruxAction kShowVerticalTabToggleButtonAction = {
    .id = side_panel::customize_chrome::mojom::ActionId::
        kShowVerticalTabToggleButton,
    .display_name_resource_id =
        IDS_CUSTOMIZE_TOOLBAR_TOGGLE_VERTICAL_TAB_BUTTON,
    .anchor =
        side_panel::customize_chrome::mojom::ActionId::kShowAddBookmarkButton,
    .category = side_panel::customize_chrome::mojom::CategoryId::kNavigation,
    .pref_name = crux_tabs::kVerticalTabsShowToggleButton,
    .icon = kLeoWindowTabsVerticalExpandedIcon};

inline constexpr CruxAction kShowPwaInstallAction = {
    .id = side_panel::customize_chrome::mojom::ActionId::kShowPwaInstall,
    .display_name_resource_id = IDS_CUSTOMIZE_TOOLBAR_TOGGLE_PWA_INSTALL,
    .anchor = side_panel::customize_chrome::mojom::ActionId::
        kShowPwaInstall,  // assign id of itself to append to the end of the
                          // list
    .category = side_panel::customize_chrome::mojom::CategoryId::kAddressBar,
    .pref_name = prefs::kPinPwaInstallButton,
    .icon = kInstallDesktopChromeRefreshOldIcon};

inline constexpr auto kCruxActions =
    base::MakeFixedFlatMap<side_panel::customize_chrome::mojom::ActionId,
                           const CruxAction*>({
        {kShowAddBookmarkButton.id, &kShowAddBookmarkButton},
        {kShowSidePanelAction.id, &kShowSidePanelAction},
        {kShowScreenshotAction.id, &kShowScreenshotAction},
#if BUILDFLAG(ENABLE_CRUX_WALLET)
        {kShowWalletAction.id, &kShowWalletAction},
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)
#if BUILDFLAG(ENABLE_AI_CHAT)
        {kShowAIChatAction.id, &kShowAIChatAction},
#endif  // BUILDFLAG(ENABLE_AI_CHAT)
#if BUILDFLAG(ENABLE_CRUX_VPN)
        {kShowVPNAction.id, &kShowVPNAction},
#endif  // BUILDFLAG(ENABLE_CRUX_VPN)
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
        {kShowReward.id, &kShowReward},
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
#if BUILDFLAG(ENABLE_CRUX_NEWS)
        {kShowCruxNews.id, &kShowCruxNews},
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)
        {kShowVerticalTabToggleButtonAction.id,
         &kShowVerticalTabToggleButtonAction},
        {kShowPwaInstallAction.id, &kShowPwaInstallAction},
    });

}  // namespace customize_chrome

#endif  // CRUX_BROWSER_UI_WEBUI_SIDE_PANEL_CUSTOMIZE_CHROME_CUSTOMIZE_TOOLBAR_CRUX_ACTION_H_
