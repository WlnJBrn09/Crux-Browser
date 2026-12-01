/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/browser/ui/views/frame/horizontal_tab_strip_region_view.h"

#include "crux/browser/ui/views/frame/crux_tab_strip_region_view.h"
#include "crux/browser/ui/views/tabs/crux_browser_tab_strip_controller.h"
#include "crux/browser/ui/views/tabs/crux_new_tab_button.h"
#include "crux/browser/ui/views/tabs/crux_tab_hover_card_controller.h"
#include "crux/browser/ui/views/tabs/crux_tab_strip.h"
#include "chrome/browser/ui/tabs/features.h"

// Defined in crux_tab_strip_region_view.cc.
std::unique_ptr<TabStripRegionView> CreateCruxHorizontalTabStripRegionView(
    BrowserView* browser_view);

#include <chrome/browser/ui/views/frame/horizontal_tab_strip_region_view.cc>
