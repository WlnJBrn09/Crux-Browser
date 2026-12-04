/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_SEARCH_ENGINES_SEARCH_ENGINE_PROVIDER_UTIL_H_
#define CRUX_BROWSER_SEARCH_ENGINES_SEARCH_ENGINE_PROVIDER_UTIL_H_

class Profile;
class PrefService;

namespace crux {

// Sets the private window default to DuckDuckGo.
void SetFallbackDefaultPrivateSearchProvider(Profile& profile);

// Initialize default provider for private profile.
void PrepareDefaultPrivateSearchProviderDataIfNeeded(Profile& profile);

// Update TemplareURLData with provider guid.
void UpdateDefaultPrivateSearchProviderData(Profile& profile);
void ResetDefaultPrivateSearchProvider(Profile& profile);

void PrepareSearchSuggestionsConfig(PrefService& local_state, bool first_run);
void UpdateDefaultSearchSuggestionsPrefs(PrefService& local_state,
                                         PrefService& profile_prefs);

}  // namespace crux

#endif  // CRUX_BROWSER_SEARCH_ENGINES_SEARCH_ENGINE_PROVIDER_UTIL_H_
