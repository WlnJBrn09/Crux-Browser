/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_TABS_CRUX_TAB_MODE_H_
#define CRUX_BROWSER_UI_TABS_CRUX_TAB_MODE_H_

#include "crux/browser/ui/tabs/crux_tab_prefs.h"

class PrefService;

namespace crux_tabs {

// The layout the profile shows now. That is the stored choice while it still
// matches the vertical tab and focus mode prefs (other UI flips those), and
// otherwise the plain mode those prefs amount to.
CruxTabMode GetEffectiveCruxTabMode(const PrefService& prefs);

// Whether tabs use the Safari layout: under the toolbar, sharing its width.
bool IsSafariTabLayout(const PrefService& prefs);

// Switches to `mode`, setting the prefs it implies. `local_state` holds the
// compact tab strip pref; it may be null in tests.
void SetCruxTabMode(PrefService& prefs,
                    PrefService* local_state,
                    CruxTabMode mode);

}  // namespace crux_tabs

#endif  // CRUX_BROWSER_UI_TABS_CRUX_TAB_MODE_H_
