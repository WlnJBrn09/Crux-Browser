// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_PREFS_H_
#define CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_PREFS_H_

#include "build/build_config.h"

namespace crux_search {
namespace prefs {

inline constexpr char kDailyAsked[] = "crux.crux_search.daily_asked";
inline constexpr char kTotalAsked[] = "crux.crux_search.total_asked";
#if BUILDFLAG(IS_ANDROID)
inline constexpr char kFetchFromNative[] =
    "crux.crux_search.fetch_se_from_native";
#endif

inline constexpr char kBackupResultsDailyRequestCount[] =
    "crux.search.backup_results.daily_request_count";
inline constexpr char kBackupResultsDailyRequestWindowStart[] =
    "crux.search.backup_results.daily_request_window_start";
inline constexpr char kBackupResultsLastViewWidth[] =
    "crux.search.backup_results.last_view_width";
inline constexpr char kBackupResultsLastViewHeight[] =
    "crux.search.backup_results.last_view_height";
inline constexpr char kBackupResultsLastWindowX[] =
    "crux.search.backup_results.last_window_x";
inline constexpr char kBackupResultsLastWindowY[] =
    "crux.search.backup_results.last_window_y";
inline constexpr char kBackupResultsLastWindowWidth[] =
    "crux.search.backup_results.last_window_width";
inline constexpr char kBackupResultsLastWindowHeight[] =
    "crux.search.backup_results.last_window_height";

inline constexpr char kBackupResultsTotalQueryCount[] =
    "crux.search.backup_results.total_query_count";
inline constexpr char kBackupResultsFailedQueryCount[] =
    "crux.search.backup_results.failed_query_count";
inline constexpr char kBackupResultsLastReportTime[] =
    "crux.search.backup_results.last_report_time";

// Deprecated 07/2026
inline constexpr char kBackupResultsLastQueryTime[] =
    "crux.search.backup_results.last_query_time";
inline constexpr char kBackupResultsFailuresStorage[] =
    "crux.search.backup_results.failures_storage";

}  // namespace prefs
}  // namespace crux_search

#endif  // CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_PREFS_H_
