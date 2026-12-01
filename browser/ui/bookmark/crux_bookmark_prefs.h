/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_BOOKMARK_CRUX_BOOKMARK_PREFS_H_
#define CRUX_BROWSER_UI_BOOKMARK_CRUX_BOOKMARK_PREFS_H_

class PrefRegistrySimple;

namespace crux::bookmarks::prefs {

inline constexpr char kShowAllBookmarksButton[] =
    "crux.bookmarks.show_all_bookmarks_button";

void RegisterProfilePrefs(PrefRegistrySimple* registry);

}  // namespace crux::bookmarks::prefs

#endif  // CRUX_BROWSER_UI_BOOKMARK_CRUX_BOOKMARK_PREFS_H_
