/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_WELCOME_PAGE_CRUX_WELCOME_PAGE_PREFS_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_WELCOME_PAGE_CRUX_WELCOME_PAGE_PREFS_H_

class PrefRegistrySimple;
class PrefService;

namespace crux_welcome_page::prefs {

inline constexpr char kHasSeenCruxWelcomePage[] =
    "crux.has_seen_crux_welcome_page";

void RegisterProfilePrefs(PrefRegistrySimple* registry);
void MigratePrefs(PrefService* prefs);

}  // namespace crux_welcome_page::prefs

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_WELCOME_PAGE_CRUX_WELCOME_PAGE_PREFS_H_
