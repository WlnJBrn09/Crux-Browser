/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

// CruxAvatarToolbarButton and CruxBrowserAppMenuButton are substituted into
// ToolbarView::Init() in place of their upstream base classes via plaster, see
// crux/rewrite/chrome/browser/ui/views/toolbar/toolbar_view.cc.yaml
#include "crux/browser/ui/views/profiles/crux_avatar_toolbar_button.h"
#include "crux/browser/ui/views/toolbar/crux_browser_app_menu_button.h"
#include "chrome/browser/ui/views/location_bar/location_bar_view.h"
#include "extensions/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_EXTENSIONS)
#include "crux/browser/ui/views/location_bar/crux_location_bar_view.h"
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS)
using LocationBarViewAlias = CruxLocationBarView;
#else
using LocationBarViewAlias = LocationBarView;
#endif

#include <chrome/browser/ui/views/toolbar/toolbar_view.cc>
