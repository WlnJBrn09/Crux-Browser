// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_NTP_BACKGROUND_IMAGES_COMMON_PREF_NAMES_H_
#define CRUX_COMPONENTS_NTP_BACKGROUND_IMAGES_COMMON_PREF_NAMES_H_

namespace ntp_background_images::prefs {

inline constexpr char kNewTabTakeoverNotificationDismissed[] =
    "crux.branded_wallpaper_notification_dismissed";
inline constexpr char kNewTabPageShowBackgroundImage[] =
    "crux.new_tab_page.show_background_image";
inline constexpr char kNewTabTakeoverInfobarRemainingDisplayCount[] =
    "crux.new_tab_page.new_tab_takeover_infobar_remaining_display_count";
inline constexpr char kNewTabTakeoverDisclosureTooltipRemainingDisplayCount[] =
    "crux.new_tab_page.new_tab_takeover_disclosure_tooltip_remaining_"
    "display_count";

}  // namespace ntp_background_images::prefs

#endif  // CRUX_COMPONENTS_NTP_BACKGROUND_IMAGES_COMMON_PREF_NAMES_H_
