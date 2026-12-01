/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SPEEDREADER_SPEEDREADER_PREF_NAMES_H_
#define CRUX_COMPONENTS_SPEEDREADER_SPEEDREADER_PREF_NAMES_H_

namespace speedreader {

// Deprecated - migrated to kSpeedreaderPrefFeatureEnabled and
// kSpeedreaderAllowedForAllReadableSites (08/2025)
// java_cpp_string.py doesn't work when the variable is constexpr
inline constexpr char kSpeedreaderPrefEnabledDeprecated[] =
    "crux.speedreader.enabled";

// Set if Speedreader was enabled at least once
inline constexpr char kSpeedreaderPrefEverEnabled[] =
    "crux.speedreader.ever_enabled";

// Number of times the user has toggled Speedreader
inline constexpr char kSpeedreaderPrefToggleCount[] =
    "crux.speedreader.toggle_count";

// Number of times the "Enable Speedreader" button was shown automatically
inline constexpr char kSpeedreaderPrefPromptCount[] =
    "crux.speedreader.prompt_count";

// The theme selected by the user. If it has a default value then system theme
// should be used.
inline constexpr char kSpeedreaderPrefTheme[] = "crux.speedreader.theme";

inline constexpr char kSpeedreaderPrefFontSize[] =
    "crux.speedreader.font_size";

inline constexpr char kSpeedreaderPrefFontFamily[] =
    "crux.speedreader.font_family";

inline constexpr char kSpeedreaderPrefColumnWidth[] =
    "crux.speedreader.column_width";

inline constexpr char kSpeedreaderPrefTtsVoice[] =
    "crux.speedreader.tts_voice";

inline constexpr char kSpeedreaderPrefTtsSpeed[] =
    "crux.speedreader.tts_speed";

inline constexpr char kSpeedreaderPageViewsStoragePref[] =
    "crux.speedreader.page_views";

// Top-level feature toggle for Speedreader (named feature_enabled to
// distinguish from the legacy "enabled" pref which actually controls all-sites
// behavior)
inline constexpr char kSpeedreaderEnabled[] =
    "crux.speedreader.feature_enabled";

// Whether Speedreader should be enabled for all sites
inline constexpr char kSpeedreaderAllowedForAllReadableSites[] =
    "crux.speedreader.enabled_for_all_sites";

}  // namespace speedreader

#endif  // CRUX_COMPONENTS_SPEEDREADER_SPEEDREADER_PREF_NAMES_H_
