/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_SEARCH_COMMON_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_SEARCH_COMMON_PREF_NAMES_H_

namespace crux_search::prefs {

// Set when the `newtab_v1` NTP searchbox source was enabled via the day zero
// experiment at install time, so that it remains enabled afterwards.
inline constexpr char kNewTabV1SourceEnabledAtFirstRun[] =
    "crux.crux_search.new_tab_v1_first_run";

// Suffix appended to the `newtab_v1` source: "c" if the source was enabled at
// first run, otherwise "b".
inline constexpr char kNewTabV1SourceSuffix[] =
    "crux.crux_search.new_tab_v1_source_suffix";

}  // namespace crux_search::prefs

#endif  // CRUX_COMPONENTS_CRUX_SEARCH_COMMON_PREF_NAMES_H_
