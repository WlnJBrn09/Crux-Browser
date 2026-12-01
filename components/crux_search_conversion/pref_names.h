/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_PREF_NAMES_H_

class PrefService;

namespace crux_search_conversion::prefs {

inline constexpr char kDismissed[] = "crux.crux_search_conversion.dismissed";
inline constexpr char kMaybeLaterClickedTime[] =
    "crux.crux_search_conversion.maybe_later_clicked_time";

// Index ranges from 0 to 1 and it's matched DDGTypeC to DDGTypeD.
// It's the type index for now.
inline constexpr char kDDGBannerTypeIndex[] =
    "crux.crux_search_conversion.ddg_banner_type_index";

// It's the time that current index type is shown first.
// We rotate 4 types when specific time is passed.
inline constexpr char kLatestDDGBannerTypeFirstShownTime[] =
    "crux.crux_search_conversion.latest_ddg_banner_type_first_shown_time";

inline constexpr char kShowNTPSearchBox[] =
    "crux.crux_search.show-ntp-search";

inline constexpr char kShowNTPChatInput[] = "crux.crux_search.show-ntp-chat";

inline constexpr char kMigratedNTPChatInputFromSearch[] =
    "crux.crux_search.migrated-ntp-chat-from-search";

inline constexpr char kLastUsedNTPSearchEngine[] =
    "crux.crux_search.last-used-ntp-search-engine";

// Determines whether the search box on the NTP prompts the user to enable
// search suggestions.
inline constexpr char kPromptEnableSuggestions[] =
    "crux.crux_search.ntp-search_prompt_enable_suggestions";

inline constexpr char kP3AActionStatuses[] =
    "crux.crux_search_conversion.action_statuses";

inline constexpr char kP3ADefaultEngineConverted[] =
    "crux.crux_search_conversion.default_changed";
inline constexpr char kP3AQueryCountBeforeChurn[] =
    "crux.crux_search_conversion.query_count";
inline constexpr char kP3AAlreadyChurned[] =
    "crux.crux_search_conversion.already_churned";

inline constexpr char kP3ABannerShown[] =
    "crux.crux_search_conversion.banner_shown";  // DEPRECATED
inline constexpr char kP3ABannerTriggered[] =
    "crux.crux_search_conversion.banner_triggered";  // DEPRECATED
inline constexpr char kP3AButtonShown[] =
    "crux.crux_search_conversion.button_shown";  // DEPRECATED
inline constexpr char kP3ANTPShown[] =
    "crux.crux_search_conversion.ntp_shown";  // DEPRECATED
inline constexpr char kP3AButtonTriggered[] =
    "crux.crux_search_conversion.button_triggered";  // DEPRECATED
inline constexpr char kP3ANTPTriggered[] =
    "crux.crux_search_conversion.ntp_triggered";  // DEPRECATED

}  // namespace crux_search_conversion::prefs

#endif  // CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_PREF_NAMES_H_
