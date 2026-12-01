/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/misc_metrics/crux_search_metrics.h"

#include "base/containers/fixed_flat_map.h"
#include "base/containers/map_util.h"
#include "base/metrics/histogram_functions.h"
#include "base/no_destructor.h"
#include "crux/components/misc_metrics/page_percentage_metrics.h"
#include "crux/components/misc_metrics/pref_names.h"
#include "crux/components/p3a_utils/bucket.h"
#include "crux/components/search_engines/crux_prepopulated_engines.h"
#include "build/build_config.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/pref_service.h"
#include "components/prefs/scoped_user_pref_update.h"
#include "components/search_engines/template_url.h"
#include "components/search_engines/template_url_service.h"

namespace misc_metrics {

namespace {

// Buckets for DailyQueries. Answers 0 and 1 are reserved for the zero-query
// cases (no navigation and had navigation respectively), so two dummy leading
// values push real query counts to indices 2 and above.
constexpr int kDailyQueriesBuckets[] = {0, 0, 3, 7};
constexpr char kQueriesCountKey[] = "queries";
constexpr char kAnyNavigationKey[] = "any_navigation";
constexpr char kPrimaryQueriesCountKey[] = "primary";
constexpr char kOmniboxTypedCountKey[] = "omnibox_typed";
constexpr char kOmniboxSuggestionCountKey[] = "omnibox_suggestion";
constexpr char kNTPSearchCountKey[] = "ntp_search";
#if BUILDFLAG(IS_ANDROID)
constexpr char kQuickSearchCountKey[] = "quick_search";
constexpr char kQuickSearchKeyword[] = ":br";
constexpr char kWidgetSearchCountKey[] = "widget_search";
#endif  // BUILDFLAG(IS_ANDROID)

bool IsCruxSearchURL(const GURL& url) {
  static const base::NoDestructor<GURL> kCruxSearchURL(
      TemplateURLPrepopulateData::crux_search.search_url);
  return url.host() == kCruxSearchURL->host() &&
         url.path() == kCruxSearchURL->path() && url.has_query();
}

constexpr auto kDailyQueriesHistogramMap =
    base::MakeFixedFlatMap<SearchEngineType, const char*>({
        {SEARCH_ENGINE_BRAVE, kSearchDailyQueriesCruxDefaultHistogramName},
        {SEARCH_ENGINE_GOOGLE, kSearchDailyQueriesGoogleDefaultHistogramName},
        {SEARCH_ENGINE_DUCKDUCKGO, kSearchDailyQueriesDDGDefaultHistogramName},
        {SEARCH_ENGINE_YAHOO, kSearchDailyQueriesYahooDefaultHistogramName},
    });

}  // namespace

CruxSearchMetrics::CruxSearchMetrics(PrefService* local_state,
                                       TemplateURLService* template_url_service)
    : PagePercentageMetrics(local_state,
                            kMiscMetricsCruxSearchQueryCounts,
                            kMiscMetricsCruxSearchReportFrameStartTime),
      template_url_service_(template_url_service) {
  ReportAllMetrics();
}

CruxSearchMetrics::~CruxSearchMetrics() = default;

void CruxSearchMetrics::RegisterPrefs(PrefRegistrySimple* registry) {
  CHECK(registry);
  registry->RegisterTimePref(kMiscMetricsCruxSearchReportFrameStartTime, {});
  registry->RegisterDictionaryPref(kMiscMetricsCruxSearchQueryCounts);
}

void CruxSearchMetrics::MaybeRecordCruxQuery(const GURL& previous_url,
                                               const GURL& current_url) {
  ScopedDictPrefUpdate(local_state_, kMiscMetricsCruxSearchQueryCounts)
      ->Set(kAnyNavigationKey, true);

  if (!IsCruxSearchURL(current_url)) {
    return;
  }

  IncrementDictCount(kQueriesCountKey);

  // Determine if this is a primary query (previous page was NOT a Crux
  // Search results page)
  bool is_primary = !IsCruxSearchURL(previous_url);
  if (is_primary) {
    IncrementDictCount(kPrimaryQueriesCountKey);
  }
}

void CruxSearchMetrics::MaybeRecordOmniboxQuery(const GURL& destination_url,
                                                 bool is_suggestion) {
  if (!IsCruxSearchURL(destination_url)) {
    return;
  }

  auto* key =
      is_suggestion ? kOmniboxSuggestionCountKey : kOmniboxTypedCountKey;
  IncrementDictCount(key);
}

void CruxSearchMetrics::ClearQueryCounts() {
  local_state_->SetDict(kMiscMetricsCruxSearchQueryCounts, {});
}

void CruxSearchMetrics::MaybeRecordNTPSearch(int64_t engine_prepopulate_id) {
  if (engine_prepopulate_id !=
      static_cast<int64_t>(
          TemplateURLPrepopulateData::CruxPrepopulatedEngineID::
              PREPOPULATED_ENGINE_ID_CRUX)) {
    return;
  }
  IncrementDictCount(kNTPSearchCountKey);
}

#if BUILDFLAG(IS_ANDROID)
void CruxSearchMetrics::MaybeRecordQuickSearch(bool is_leo,
                                                std::string_view keyword) {
  if (is_leo || keyword != kQuickSearchKeyword) {
    return;
  }
  IncrementDictCount(kQuickSearchCountKey);
}

void CruxSearchMetrics::MaybeRecordWidgetSearch(const GURL& url) {
  if (!IsCruxSearchURL(url)) {
    return;
  }
  if (last_intent_url_ && *last_intent_url_ == url.spec()) {
    return;
  }
  last_intent_url_ = url.spec();
  IncrementDictCount(kWidgetSearchCountKey);
}
#endif  // BUILDFLAG(IS_ANDROID)

void CruxSearchMetrics::ReportAllMetrics() {
  if (!HasReportIntervalElapsed()) {
    return;
  }

  const TemplateURL* provider =
      template_url_service_->GetDefaultSearchProvider();
  if (!provider) {
    return;
  }

  SearchEngineType engine_type =
      provider->GetEngineType(template_url_service_->search_terms_data());

  const base::DictValue& counts =
      local_state_->GetDict(kMiscMetricsCruxSearchQueryCounts);
  int sum = counts.FindInt(kQueriesCountKey).value_or(0);
  bool any_navigation = counts.FindBool(kAnyNavigationKey).value_or(false);

  auto* histogram_name_ptr =
      base::FindOrNull(kDailyQueriesHistogramMap, engine_type);
  auto* histogram_name = histogram_name_ptr
                             ? *histogram_name_ptr
                             : kSearchDailyQueriesOtherDefaultHistogramName;

  if (sum == 0) {
    base::UmaHistogramExactLinear(histogram_name, any_navigation ? 1 : 0,
                                  std::size(kDailyQueriesBuckets) + 1);
  } else {
    p3a_utils::RecordToHistogramBucket(histogram_name, kDailyQueriesBuckets,
                                       sum);
  }

  int primary_queries = counts.FindInt(kPrimaryQueriesCountKey).value_or(0);
  if (primary_queries > 0) {
    RecordPercentageHistogram(counts, primary_queries, kOmniboxTypedCountKey,
                              kSearchOmniboxTypedPercentHistogramName);
    RecordPercentageHistogram(counts, primary_queries,
                              kOmniboxSuggestionCountKey,
                              kSearchOmniboxSuggestionPercentHistogramName);
    RecordPercentageHistogram(counts, primary_queries, kNTPSearchCountKey,
                              kSearchNTPSearchPercentHistogramName);
#if BUILDFLAG(IS_ANDROID)
    RecordPercentageHistogram(counts, primary_queries, kQuickSearchCountKey,
                              kSearchQuickSearchPercentHistogramName);
    RecordPercentageHistogram(counts, primary_queries, kWidgetSearchCountKey,
                              kSearchWidgetSearchPercentHistogramName);
#endif  // BUILDFLAG(IS_ANDROID)
  }

  ResetCounts();
}

}  // namespace misc_metrics
