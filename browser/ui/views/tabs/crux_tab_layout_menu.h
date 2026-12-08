/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_TABS_CRUX_TAB_LAYOUT_MENU_H_
#define CRUX_BROWSER_UI_VIEWS_TABS_CRUX_TAB_LAYOUT_MENU_H_

class BrowserWindowInterface;

namespace crux_tabs {

// Opens the tab layout menu (Ctrl+L) at the top of `browser`'s page area, with
// the current layout highlighted: arrows move, Enter picks, Escape closes.
void ShowTabLayoutMenu(BrowserWindowInterface* browser);

}  // namespace crux_tabs

#endif  // CRUX_BROWSER_UI_VIEWS_TABS_CRUX_TAB_LAYOUT_MENU_H_
