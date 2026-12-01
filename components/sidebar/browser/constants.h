/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SIDEBAR_BROWSER_CONSTANTS_H_
#define CRUX_COMPONENTS_SIDEBAR_BROWSER_CONSTANTS_H_

#include "crux/components/crux_talk/buildflags/buildflags.h"

namespace sidebar {

inline constexpr char kSidebarItemURLKey[] = "url";
inline constexpr char kSidebarItemTypeKey[] = "type";
inline constexpr char kSidebarItemBuiltInItemTypeKey[] = "built_in_item_type";
inline constexpr char kSidebarItemTitleKey[] = "title";
// Whether a web item opens as a web panel. Stored under its original name,
// which predates built-in items being able to open panels too.
inline constexpr char kSidebarItemWebPanelKey[] = "open_in_panel";

#if BUILDFLAG(ENABLE_CRUX_TALK)
// list is provided from chrome layer.
inline constexpr char kCruxTalkURL[] = "https://talk.brave.com/widget";
inline constexpr char kCruxTalkHost[] = "talk.brave.com";
#endif

}  // namespace sidebar

#endif  // CRUX_COMPONENTS_SIDEBAR_BROWSER_CONSTANTS_H_
