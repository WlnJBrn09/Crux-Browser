/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_PRIVATE_NEW_TAB_UI_COMMON_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_PRIVATE_NEW_TAB_UI_COMMON_PREF_NAMES_H_

class PrefRegistrySimple;

namespace crux_private_new_tab::prefs {

inline constexpr char kCruxPrivateWindowDisclaimerDismissed[] =
    "crux.crux_private_new_tab.private_window_disclaimer_dismissed";
inline constexpr char kCruxTorWindowDisclaimerDismissed[] =
    "crux.crux_private_new_tab.tor_window_disclaimer_dismissed";

void RegisterProfilePrefs(PrefRegistrySimple* registry);

}  // namespace crux_private_new_tab::prefs

#endif  // CRUX_COMPONENTS_CRUX_PRIVATE_NEW_TAB_UI_COMMON_PREF_NAMES_H_
