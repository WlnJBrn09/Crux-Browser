// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_NEWS_COMMON_P3A_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_NEWS_COMMON_P3A_PREF_NAMES_H_

class PrefService;
class PrefRegistrySimple;

namespace crux_news::p3a::prefs {

inline constexpr char kCruxNewsWeeklySessionCount[] =
    "crux.today.p3a_weekly_session_count";
inline constexpr char kCruxNewsWeeklyDisplayAdViewedCount[] =
    "crux.today.p3a_weekly_display_ad_viewed_count";
inline constexpr char kCruxNewsWeeklyAddedDirectFeedsCount[] =
    "crux.today.p3a_weekly_added_direct_feeds_count";
inline constexpr char kCruxNewsTotalCardViews[] =
    "crux.today.p3a_total_card_views";
inline constexpr char kCruxNewsTotalCardVisits[] =
    "crux.today.p3a_total_card_visits";
inline constexpr char kCruxNewsVisitDepthSum[] =
    "crux.today.p3a_card_visit_depth_sum";
inline constexpr char kCruxNewsTotalSidebarFilterUsages[] =
    "crux.today.p3a_total_sidebar_filter_usages";
inline constexpr char kCruxNewsFirstSessionTime[] =
    "crux.today.p3a_first_session_time";
inline constexpr char kCruxNewsUsedSecondDay[] =
    "crux.today.p3a_used_second_day";
inline constexpr char kCruxNewsLastSessionTime[] =
    "crux.today.p3a_last_session_time";
inline constexpr char kCruxNewsWasEverEnabled[] =
    "crux.today.p3a_was_ever_enabled";

void RegisterProfileNewsMetricsPrefs(PrefRegistrySimple* registry);
void RegisterProfileNewsMetricsPrefsForMigration(PrefRegistrySimple* registry);
void MigrateObsoleteProfileNewsMetricsPrefs(PrefService* prefs);

}  // namespace crux_news::p3a::prefs

#endif  // CRUX_COMPONENTS_CRUX_NEWS_COMMON_P3A_PREF_NAMES_H_
