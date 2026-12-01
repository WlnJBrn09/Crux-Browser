// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_news/common/p3a_pref_names.h"

#include "crux/components/p3a_utils/feature_usage.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/pref_service.h"

namespace crux_news::p3a::prefs {

void RegisterProfileNewsMetricsPrefs(PrefRegistrySimple* registry) {
  registry->RegisterListPref(kCruxNewsWeeklySessionCount);
  registry->RegisterListPref(kCruxNewsWeeklyAddedDirectFeedsCount);
  registry->RegisterListPref(kCruxNewsTotalCardViews);
  registry->RegisterListPref(kCruxNewsTotalCardVisits);
  registry->RegisterListPref(kCruxNewsVisitDepthSum);
  registry->RegisterListPref(kCruxNewsTotalSidebarFilterUsages);
  p3a_utils::RegisterFeatureUsagePrefs(
      registry, prefs::kCruxNewsFirstSessionTime,
      prefs::kCruxNewsLastSessionTime, prefs::kCruxNewsUsedSecondDay, nullptr,
      nullptr);
  registry->RegisterBooleanPref(kCruxNewsWasEverEnabled, false);
}

void RegisterProfileNewsMetricsPrefsForMigration(PrefRegistrySimple* registry) {
  registry->RegisterListPref(
      kCruxNewsWeeklyDisplayAdViewedCount);  // Added 11/2025
}

void MigrateObsoleteProfileNewsMetricsPrefs(PrefService* prefs) {
  prefs->ClearPref(prefs::kCruxNewsWeeklyDisplayAdViewedCount);
}

}  // namespace crux_news::p3a::prefs
