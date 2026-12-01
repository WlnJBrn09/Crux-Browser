/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_MISC_METRICS_PREF_NAMES_H_
#define CRUX_COMPONENTS_MISC_METRICS_PREF_NAMES_H_

namespace misc_metrics {
inline constexpr char kMiscMetricsBrowserUsageList[] =
    "crux.misc_metrics.browser_usage";
inline constexpr char kMiscMetricsMenuDismissStorage[] =
    "crux.misc_metrics.menu_dismiss_storage";
inline constexpr char kMiscMetricsMenuGroupActionCounts[] =
    "crux.misc_metrics.menu_group_actions";
inline constexpr char kMiscMetricsMenuShownStorage[] =
    "crux.misc_metrics.menu_shown_storage";
inline constexpr char kMiscMetricsPagesLoadedCount[] =
    "crux.core_metrics.pages_loaded";
inline constexpr char kMiscMetricsPagesReloadedCount[] =
    "crux.core_metrics.pages_reloaded";
inline constexpr char kMiscMetricsInterstitialAllowDecisionCount[] =
    "crux.misc_metrics.interstitial_allow_decisions";
inline constexpr char kMiscMetricsFailedHTTPSUpgradeCount[] =
    "crux.misc_metrics.failed_https_upgrades";
inline constexpr char kMiscMetricsFailedHTTPSUpgradeMetricAddedTime[] =
    "crux.misc_metrics.failed_https_upgrade_metric_added_time";
inline constexpr char kMiscMetricsPrivacyHubViews[] =
    "crux.misc_metrics.privacy_hub_views";
inline constexpr char kMiscMetricsOpenTabsStorage[] =
    "crux.misc_metrics.open_tabs_storage";
inline constexpr char kMiscMetricsGroupTabsStorage[] =
    "crux.misc_metrics.group_tabs_storage";
inline constexpr char kMiscMetricsPinnedTabsStorage[] =
    "crux.misc_metrics.pinned_tabs_storage";

inline constexpr char kMiscMetricsSearchSwitchedAwayFromCrux[] =
    "crux.misc_metrics.search_switched_from_crux";
inline constexpr char kMiscMetricsSearchCruxQueryCount[] =
    "crux.misc_metrics.search_crux_query_count";
inline constexpr char kMiscMetricsCruxSearchReportFrameStartTime[] =
    "crux.misc_metrics.crux_search_report_frame_start_time";
inline constexpr char kMiscMetricsCruxSearchQueryCounts[] =
    "crux.misc_metrics.crux_search_query_counts";

inline constexpr char kMiscMetricsTotalDnsRequestStorage[] =
    "crux.misc_metrics.total_dns_requests";
inline constexpr char kMiscMetricsUpgradedDnsRequestStorage[] =
    "crux.misc_metrics.upgraded_dns_requests";
inline constexpr char kMiscMetricsLastDohFallback[] =
    "crux.misc_metrics.last_doh_fallback";

inline constexpr char kDailyUptimesListPrefName[] =
    "daily_uptimes";  // DEPRECATED
inline constexpr char kDailyUptimeSumPrefName[] =
    "crux.misc_metrics.uptime_sum";
inline constexpr char kDailyUptimeFrameStartTimePrefName[] =
    "crux.misc_metrics.uptime_frame_start_time_v2";
inline constexpr char kWeeklyUptimeStoragePrefName[] =
    "crux.misc_metrics.weekly_uptime_storage";

inline constexpr char kMiscMetricsTabSwitcherNewTabsStorage[] =
    "crux.misc_metrics.tab_switcher_new_tabs_storage";
inline constexpr char kMiscMetricsTotalNewTabsStorage[] =
    "crux.misc_metrics.total_new_tabs_storage";
inline constexpr char kMiscMetricsNewTabLocationBarEntriesStorage[] =
    "crux.misc_metrics.new_tab_location_bar_entries_storage";
inline constexpr char kMiscMetricsTotalLocationBarEntriesStorage[] =
    "crux.misc_metrics.total_location_bar_entries_storage";

inline constexpr char kMiscMetricsDayZeroVariantAtInstall[] =
    "crux.misc_metrics.day_zero_variant_at_install";
inline constexpr char kMiscMetricsLastDayZeroReport[] =
    "crux.misc_metrics.last_day_zero_report";

inline constexpr char kMiscMetricsNTPWidgetUsageStorage[] =
    "crux.misc_metrics.ntp_widget_usage";

inline constexpr char kMiscMetricsSplitViewUsageStorage[] =
    "crux.misc_metrics.split_view_usage";

inline constexpr char kMiscMetricsMediaSessionPlayingTime[] =
    "crux.misc_metrics.media_session_playing_time";
inline constexpr char kMiscMetricsMediaSessionActiveProcessTime[] =
    "crux.misc_metrics.media_session_active_process_time";
inline constexpr char kMiscMetricsMediaSessionFrameStartTime[] =
    "crux.misc_metrics.media_session_frame_start_time";
inline constexpr char kMiscMetricsNavSourceReportFrameStartTime[] =
    "crux.misc_metrics.nav_source_report_frame_start_time";
inline constexpr char kMiscMetricsNavSourceCounts[] =
    "crux.misc_metrics.nav_source_counts";

inline constexpr char kMiscMetricsQuickSearchActionStorage[] =
    "crux.misc_metrics.quick_search_actions";
inline constexpr char kMiscMetricsQuickSearchLastClickTime[] =
    "crux.misc_metrics.quick_search_last_click_time";

inline constexpr char kMiscMetricsCombinedSearchStudyFrameStartTime[] =
    "crux.misc_metrics.combined_search_study_frame_start_time";
inline constexpr char kMiscMetricsCombinedSearchStudySearchMade[] =
    "crux.misc_metrics.combined_search_study_search_made";
inline constexpr char kMiscMetricsCombinedSearchStudyMediaTime[] =
    "crux.misc_metrics.combined_search_study_media_time";

inline constexpr char kMiscMetricsFingerprintHashes[] =
    "crux.misc_metrics.fp_hashes";
inline constexpr char kMiscMetricsFingerprintChangeCounts[] =
    "crux.misc_metrics.fp_change_counts";  // DEPRECATED
inline constexpr char kMiscMetricsFingerprintReportFrameStartTime[] =
    "crux.misc_metrics.fp_report_frame_start_time";
inline constexpr char kMiscMetricsFingerprintLastExecutionTime[] =
    "crux.misc_metrics.fp_last_execution_time";

// Recorded in page_load_metrics_initialize.cc via captcha_metrics.cc
inline constexpr char kMiscMetricsCaptchaDictionaryPref[] =
    "crux.misc_metrics.captcha_dict";
// This helps in respecting the 24 hours boundary from the last time the
// metrics was recorded. Metrics are recorded from inside the browser
// process which keeps track of a 24 hour timer in-memory. So, if the
// process dies and restarted again within the 24h mark, we wouldn't want to
// emit the histogram again. So, keeping this last track timer helps to keep
// that window tight across process restarts. See captcha_metrics.cc for
// implementation details.
inline constexpr char kMiscMetricsCaptchaLastRecordTime[] =
    "crux.misc_metrics.captcha_last_record_time";

}  // namespace misc_metrics

#endif  // CRUX_COMPONENTS_MISC_METRICS_PREF_NAMES_H_
