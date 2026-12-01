/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "chrome/browser/ui/views/frame/browser_root_view.h"

#include "chrome/browser/defaults.h"
#include "chrome/browser/profiles/profile.h"

class PrefService;

// Defined in //crux/browser/ui:crux_tab_prefs, linked through
// //crux/browser:core.
namespace crux_tabs {
bool IsScrollableHorizontalTabStripEnabled(const PrefService* prefs);
}  // namespace crux_tabs

#include <chrome/browser/ui/views/frame/browser_root_view.cc>
