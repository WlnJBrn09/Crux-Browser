/* Copyright (c) 2026 The Crux Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef BRAVE_COMPONENTS_MISC_METRICS_BRAVE_SEARCH_METRICS_H_
#define BRAVE_COMPONENTS_MISC_METRICS_BRAVE_SEARCH_METRICS_H_

#include <optional>
#include <string>
#include <string_view>

#include "base/time/time.h"
#include "brave/components/misc_metrics/page_percentage_metrics.h"
#include "build/build_config.h"
#include "url/gurl.h"

class PrefRegistrySimple;
class PrefService;
class TemplateURLService;

namespace misc_metrics {

inline constexpr char kSearchDailyQueriesBraveDefaultHistogramName[] =
    "Crux.Search.DailyQueries.BraveDefault.2";
inline constexpr char kSearchDailyQueriesGoogleDefaultHistogramName[] =
    "Crux.Search.DailyQueries.GoogleDefault.2";
inline constexpr char kSearchDailyQueriesDDGDefaultHistogramName[] =
    "Crux.Search.DailyQueries.DDGDefault.2";
inline constexpr char kSearchDailyQueriesYahooDefaultHistogramName[] =
    "Crux.Search.DailyQueries.YahooDefault.2";
inline constexpr char kSearchDailyQueriesOtherDefaultHistogramName[] =
    "Crux.Search.DailyQueries.OtherDefault.2";
inline constexpr char kSearchOmniboxTypedPercentHistogramName[] =
    "Crux.Search.OmniboxTypedPercent";
inline constexpr char kSearchOmniboxSuggestionPercentHistogramName[] =
    "Crux.Search.OmniboxSuggestionPercent";
inline constexpr char kSearchNTPSearchPercentHistogramName[] =
    "Crux.Search.NTPSearchPercent";
#if BUILDFLAG(IS_ANDROID)
inline constexpr char kSearchQuickSearchPercentHistogramName[] =
    "Crux.Search.QuickSearchPercent";
inline constexpr char kSearchWidgetSearchPercentHistogramName[] =
    "Crux.Search.WidgetSearchPercent";
#endif  // BUILDFLAG(IS_ANDROID)

class BraveSearchMetrics : public PagePercentageMetrics {
 public:
  BraveSearchMetrics(PrefService* local_state,
                     TemplateURLService* template_url_service);
  ~BraveSearchMetrics();

  static void RegisterPrefs(PrefRegistrySimple* registry);

  void MaybeRecordBraveQuery(const GURL& previous_url, const GURL& current_url);
  void MaybeRecordOmniboxQuery(const GURL& destination_url, bool is_suggestion);
  void MaybeRecordNTPSearch(int64_t engine_prepopulate_id);
#if BUILDFLAG(IS_ANDROID)
  // Records a quick search if the keyword matches ":br" and the query is not
  // via Leo.
  void MaybeRecordQuickSearch(bool is_leo, std::string_view keyword);
  // Records a widget search if the destination URL is a Crux Search URL.
  void MaybeRecordWidgetSearch(const GURL& url);
#endif  // BUILDFLAG(IS_ANDROID)

  void ClearQueryCounts();

  void ReportAllMetrics();

 private:
  raw_ptr<TemplateURLService> template_url_service_ = nullptr;
#if BUILDFLAG(IS_ANDROID)
  std::optional<std::string> last_intent_url_;
#endif  // BUILDFLAG(IS_ANDROID)
};

}  // namespace misc_metrics

#endif  // BRAVE_COMPONENTS_MISC_METRICS_BRAVE_SEARCH_METRICS_H_
