// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_news/common/pref_names.h"

#include "crux/components/crux_news/common/locales_helper.h"
#include "crux/components/crux_news/common/p3a_pref_names.h"
#include "crux/components/p3a_utils/feature_usage.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/pref_service.h"

namespace crux_news {
namespace prefs {

void RegisterProfilePrefs(PrefRegistrySimple* registry) {
  registry->RegisterBooleanPref(kShouldShowToolbarButton, true);
  registry->RegisterBooleanPref(kNewTabPageShowToday,
                                IsUserInDefaultEnabledLocale());
  registry->RegisterBooleanPref(kCruxNewsOptedIn, false);
  registry->RegisterBooleanPref(kCruxNewsOptInTrial, false);
  registry->RegisterDictionaryPref(kCruxNewsSources);
  registry->RegisterDictionaryPref(kCruxNewsChannels);
  registry->RegisterDictionaryPref(kCruxNewsDirectFeeds);
  registry->RegisterBooleanPref(kCruxNewsOpenArticlesInNewTab, true);
  registry->RegisterBooleanPref(kCruxNewsDisabledByPolicy, false);

  crux_news::p3a::prefs::RegisterProfileNewsMetricsPrefs(registry);
}

}  // namespace prefs

bool IsEnabled(PrefService* prefs) {
  if (prefs->IsManagedPreference(prefs::kCruxNewsDisabledByPolicy) &&
      prefs->GetBoolean(prefs::kCruxNewsDisabledByPolicy)) {
    return false;
  }
  return prefs->GetBoolean(prefs::kNewTabPageShowToday) &&
         prefs->GetBoolean(prefs::kCruxNewsOptedIn);
}

}  // namespace crux_news
