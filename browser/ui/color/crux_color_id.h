/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_COLOR_CRUX_COLOR_ID_H_
#define CRUX_BROWSER_UI_COLOR_CRUX_COLOR_ID_H_

#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wayback_machine/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "chrome/browser/ui/color/chrome_color_id.h"

// clang-format off

#define CRUX_COMMON_COLOR_IDS                       \
    E_CPONLY(kColorForTest)                          \
    E_CPONLY(kColorIconBase)                         \
    E_CPONLY(kColorMenuItemSubText)                  \
    E_CPONLY(kColorBookmarkBarInstructionsText)      \
    E_CPONLY(kColorBookmarkBarInstructionsLink)      \
    E_CPONLY(kColorLocationBarFocusRing)             \
    E_CPONLY(kColorLocationBarHoveredShadow)         \
    E_CPONLY(kColorDialogDontAskAgainButton)         \
    E_CPONLY(kColorDialogDontAskAgainButtonHovered)  \
    E_CPONLY(kColorWebDiscoveryInfoBarBackground)    \
    E_CPONLY(kColorWebDiscoveryInfoBarMessage)       \
    E_CPONLY(kColorWebDiscoveryInfoBarLink)          \
    E_CPONLY(kColorWebDiscoveryInfoBarNoThanks)      \
    E_CPONLY(kColorWebDiscoveryInfoBarClose)         \
    E_CPONLY(kColorCruxDownloadToolbarButtonActive) \
    E_CPONLY(kColorCruxContentsOutline)           \
    E_CPONLY(kColorToolbarButtonActivated)

#define CRUX_SEARCH_CONVERSION_COLOR_IDS                             \
    E_CPONLY(kColorSearchConversionCloseButton)                       \
    E_CPONLY(kColorSearchConversionBannerTypeBackground)              \
    E_CPONLY(kColorSearchConversionBannerTypeBackgroundBorder)        \
    E_CPONLY(kColorSearchConversionBannerTypeBackgroundBorderHovered) \
    E_CPONLY(kColorSearchConversionBannerTypeBackgroundGradientFrom)  \
    E_CPONLY(kColorSearchConversionBannerTypeBackgroundGradientTo)    \
    E_CPONLY(kColorSearchConversionBannerTypeDescText)                \
    E_CPONLY(kColorSearchConversionButtonBorder)                      \
    E_CPONLY(kColorSearchConversionButtonBackground)                  \
    E_CPONLY(kColorSearchConversionButtonBackgroundHovered)           \
    E_CPONLY(kColorSearchConversionButtonText)                        \
    E_CPONLY(kColorSearchConversionButtonCaratRight)                  \
    E_CPONLY(kColorSearchConversionButtonCloseButton)                 \
    E_CPONLY(kColorSearchConversionButtonCloseButtonHovered)          \
    E_CPONLY(kColorSearchConversionButtonShadow1)                     \
    E_CPONLY(kColorSearchConversionButtonShadow2)

#define CRUX_SIDEBAR_COLOR_IDS                               \
    E_CPONLY(kColorSidebarAddBubbleBackground)                \
    E_CPONLY(kColorSidebarAddBubbleHeaderText)                \
    E_CPONLY(kColorSidebarAddBubbleItemTextBackgroundHovered) \
    E_CPONLY(kColorSidebarAddBubbleItemTextHovered)           \
    E_CPONLY(kColorSidebarAddBubbleItemTextNormal)            \
    E_CPONLY(kColorSidebarArrowDisabled)                      \
    E_CPONLY(kColorSidebarArrowNormal)                        \
    E_CPONLY(kColorSidebarButtonBase)                         \
    E_CPONLY(kColorSidebarButtonPressed)                      \
    E_CPONLY(kColorSidebarItemDragIndicator)                  \
    E_CPONLY(kColorSidebarSeparator)                          \
    E_CPONLY(kColorSidebarPanelHeaderTitle)                   \
    E_CPONLY(kColorSidebarPanelHeaderButton)                  \
    E_CPONLY(kColorSidebarPanelHeaderButtonHovered)

#if BUILDFLAG(ENABLE_SPEEDREADER)
#define CRUX_SPEEDREADER_COLOR_IDS      \
  E_CPONLY(kColorSpeedreaderIcon)        \
  E_CPONLY(kColorSpeedreaderToggleThumb) \
  E_CPONLY(kColorSpeedreaderToggleTrack) \
  E_CPONLY(kColorSpeedreaderToolbarBackground) \
  E_CPONLY(kColorSpeedreaderToolbarBorder) \
  E_CPONLY(kColorSpeedreaderToolbarForeground) \
  E_CPONLY(kColorSpeedreaderToolbarButtonHover) \
  E_CPONLY(kColorSpeedreaderToolbarButtonActive) \
  E_CPONLY(kColorSpeedreaderToolbarButtonActiveText)\
  E_CPONLY(kColorSpeedreaderToolbarButtonBorder)
#else
#define CRUX_SPEEDREADER_COLOR_IDS
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#define CRUX_VPN_COLOR_IDS                        \
   E_CPONLY(kColorCruxVpnButtonIconConnected)     \
    E_CPONLY(kColorCruxVpnButtonIconDisconnected) \
    E_CPONLY(kColorCruxVpnButtonIconError)        \
    E_CPONLY(kColorCruxVpnButtonBackgroundNormal) \
    E_CPONLY(kColorCruxVpnButtonErrorBackgroundNormal)
#else
#define CRUX_VPN_COLOR_IDS
#endif

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
#define CRUX_WAYBACK_MACHINE_COLOR_IDS \
    E_CPONLY(kColorWaybackMachineURLNotAvailable)
#else
#define CRUX_WAYBACK_MACHINE_COLOR_IDS
#endif

// Unfortunately, we can't have a defined(TOOLKIT_VIEWS) guard here
// as crux_color_mixer depends on this without deps to //ui/views:flags.
// But it's safe have without the guard as this file is included only when
// !is_android.
#define CRUX_VERTICAL_TAB_COLOR_IDS                        \
    E_CPONLY(kColorCruxVerticalTabSeparator)               \
    E_CPONLY(kColorCruxVerticalTabActiveBackground)        \
    E_CPONLY(kColorCruxVerticalTabHoveredBackground)       \
    E_CPONLY(kColorCruxVerticalTabInactiveBackground)      \
    E_CPONLY(kColorCruxVerticalTabNTBIconColor)            \
    E_CPONLY(kColorCruxVerticalTabNTBTextColor)            \
    E_CPONLY(kColorCruxVerticalTabNTBShortcutTextColor)

#define CRUX_SHARED_PINNED_TAB_COLOR_IDS                    \
    E_CPONLY(kColorCruxSharedPinnedTabDummyViewBackground)  \
    E_CPONLY(kColorCruxSharedPinnedTabDummyViewTitle)       \
    E_CPONLY(kColorCruxSharedPinnedTabDummyViewDescription) \
    E_CPONLY(kColorCruxSharedPinnedTabDummyViewThumbnailBorder)


#define CRUX_SPLIT_VIEW_COLOR_IDS \
    E_CPONLY(kColorCruxSplitViewTileBackgroundHorizontal) \
    E_CPONLY(kColorCruxSplitViewTileBackgroundVertical)   \
    E_CPONLY(kColorCruxSplitViewTileBackgroundBorder)     \
    E_CPONLY(kColorCruxSplitViewTileDivider)              \
    E_CPONLY(kColorCruxSplitViewActiveWebViewBorder)      \
    E_CPONLY(kColorCruxSplitViewInactiveWebViewBorder)    \
    E_CPONLY(kColorCruxSplitViewMenuButtonIcon)           \
    E_CPONLY(kColorCruxSplitViewMenuButtonBackground)     \
    E_CPONLY(kColorCruxSplitViewMenuButtonBorder)         \
    E_CPONLY(kColorCruxSplitViewMenuItemIcon)             \
    E_CPONLY(kColorCruxSplitViewUrl)


#define CRUX_PLAYLIST_COLOR_IDS                                      \
    E_CPONLY(kColorCruxPlaylistAddedIcon)                            \
    E_CPONLY(kColorCruxPlaylistCheckedIcon)                          \
    E_CPONLY(kColorCruxPlaylistSelectedBackground)                   \
    E_CPONLY(kColorCruxPlaylistListBorder)                           \
    E_CPONLY(kColorCruxPlaylistMoveDialogDescription)                \
    E_CPONLY(kColorCruxPlaylistMoveDialogCreatePlaylistAndMoveTitle) \
    E_CPONLY(kColorCruxPlaylistNewPlaylistDialogNameLabel)           \
    E_CPONLY(kColorCruxPlaylistNewPlaylistDialogItemsLabel)          \
    E_CPONLY(kColorCruxPlaylistTextInteractive)

#define CRUX_OMNIBOX_COLOR_IDS \
    E_CPONLY(kColorCruxOmniboxResultViewSeparator)

#define CRUX_EXTENSION_MENU_COLOR_IDS \
    E_CPONLY(kColorCruxExtensionMenuIcon)

#define CRUX_COLOR_IDS               \
    CRUX_COMMON_COLOR_IDS            \
    CRUX_SEARCH_CONVERSION_COLOR_IDS \
    CRUX_SIDEBAR_COLOR_IDS           \
    CRUX_SPEEDREADER_COLOR_IDS       \
    CRUX_VPN_COLOR_IDS               \
    CRUX_VERTICAL_TAB_COLOR_IDS      \
    CRUX_SHARED_PINNED_TAB_COLOR_IDS \
    CRUX_SPLIT_VIEW_COLOR_IDS        \
    CRUX_PLAYLIST_COLOR_IDS          \
    CRUX_OMNIBOX_COLOR_IDS           \
    CRUX_WAYBACK_MACHINE_COLOR_IDS   \
    CRUX_EXTENSION_MENU_COLOR_IDS

#include "ui/color/color_id_macros.inc"

enum CruxColorIds : ui::ColorId {
  kCruxColorsStart = kChromeColorsEnd,

  CRUX_COLOR_IDS

  kCruxColorsEnd,
};

#include "ui/color/color_id_macros.inc"  // NOLINT

// clang-format on

#endif  // CRUX_BROWSER_UI_COLOR_CRUX_COLOR_ID_H_
