// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/misc_metrics/new_tab_metrics.h"

#include <utility>

#include "base/metrics/histogram_macros.h"
#include "crux/components/crux_new_tab_ui/crux_new_tab_page.mojom.h"
#include "crux/components/misc_metrics/pref_names.h"
#include "crux/components/p3a_utils/bucket.h"
#include "crux/components/search_engines/crux_prepopulated_engines.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/pref_service.h"

namespace misc_metrics {

namespace {

enum class NTPSearchEngine {
  kCrux = 0,
  kGoogle,
  kDDG,
  kQwant,
  kBing,
  kStartpage,
  kEcosia,
  kOther,
  kMaxValue = kOther
};
constexpr base::TimeDelta kUpdateInterval = base::Days(1);
constexpr int kUsageBuckets[] = {10, 30, 40};

}  // namespace

using TemplateURLPrepopulateData::CruxPrepopulatedEngineID;

NewTabMetrics::NewTabMetrics(PrefService* local_state)
    : usage_storage_(local_state, kMiscMetricsNTPWidgetUsageStorage) {
  ReportCounts();
}
NewTabMetrics::~NewTabMetrics() = default;

void NewTabMetrics::RegisterPrefs(PrefRegistrySimple* registry) {
  registry->RegisterListPref(kMiscMetricsNTPWidgetUsageStorage);
}

void NewTabMetrics::Bind(
    mojo::PendingReceiver<crux_new_tab_page::mojom::NewTabMetrics> receiver) {
  receivers_.Add(this, std::move(receiver));
}

void NewTabMetrics::ReportNTPSearchDefaultEngine(
    std::optional<int64_t> prepopulate_id) {
  if (!prepopulate_id) {
    UMA_HISTOGRAM_EXACT_LINEAR(kNTPSearchEngineHistogramName, INT_MAX - 1, 8);
    return;
  }

  NTPSearchEngine search_engine = NTPSearchEngine::kOther;

  switch (*prepopulate_id) {
    case CruxPrepopulatedEngineID::PREPOPULATED_ENGINE_ID_DUCKDUCKGO:
    case CruxPrepopulatedEngineID::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_DE:
    case CruxPrepopulatedEngineID::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE:
      search_engine = NTPSearchEngine::kDDG;
      break;
    case CruxPrepopulatedEngineID::PREPOPULATED_ENGINE_ID_CRUX:
      search_engine = NTPSearchEngine::kCrux;
      break;
    case CruxPrepopulatedEngineID::PREPOPULATED_ENGINE_ID_BING:
      search_engine = NTPSearchEngine::kBing;
      break;
    case CruxPrepopulatedEngineID::PREPOPULATED_ENGINE_ID_QWANT:
      search_engine = NTPSearchEngine::kQwant;
      break;
    case CruxPrepopulatedEngineID::PREPOPULATED_ENGINE_ID_STARTPAGE:
      search_engine = NTPSearchEngine::kStartpage;
      break;
    case CruxPrepopulatedEngineID::PREPOPULATED_ENGINE_ID_ECOSIA:
      search_engine = NTPSearchEngine::kEcosia;
      break;
    case CruxPrepopulatedEngineID::PREPOPULATED_ENGINE_ID_GOOGLE:
      search_engine = NTPSearchEngine::kGoogle;
      break;
  }

  UMA_HISTOGRAM_ENUMERATION(kNTPSearchEngineHistogramName, search_engine);
}

void NewTabMetrics::ReportNTPSearchUsage(int64_t prepopulate_id) {
  if (prepopulate_id ==
      CruxPrepopulatedEngineID::PREPOPULATED_ENGINE_ID_GOOGLE) {
    UMA_HISTOGRAM_BOOLEAN(kNTPGoogleWidgetUsageHistogramName, true);
  }
  usage_storage_.AddDelta(1);
  ReportCounts();
}

void NewTabMetrics::ReportCounts() {
  int usage_count = usage_storage_.GetWeeklySum();
  if (usage_count > 0) {
    p3a_utils::RecordToHistogramBucket(kNTPSearchUsageHistogramName,
                                       kUsageBuckets, usage_count);
  }
  update_timer_.Start(FROM_HERE, base::Time::Now() + kUpdateInterval, this,
                      &NewTabMetrics::ReportCounts);
}

}  // namespace misc_metrics
