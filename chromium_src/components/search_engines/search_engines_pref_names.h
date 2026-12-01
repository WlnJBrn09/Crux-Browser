/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_COMPONENTS_SEARCH_ENGINES_SEARCH_ENGINES_PREF_NAMES_H_
#define CRUX_CHROMIUM_SRC_COMPONENTS_SEARCH_ENGINES_SEARCH_ENGINES_PREF_NAMES_H_

#include <components/search_engines/search_engines_pref_names.h>  // IWYU pragma: export

#include "crux/components/search_engines/crux_search_engines_pref_names.h"

namespace prefs {

inline constexpr char kDefaultSearchProviderByExtension[] =
    "crux.default_search_provider_by_extension";
inline constexpr char kCruxDefaultSearchVersion[] =
    "crux.search.default_version";
inline constexpr char kSyncedDefaultPrivateSearchProviderGUID[] =
    "crux.default_private_search_provider_guid";
inline constexpr char kSyncedDefaultPrivateSearchProviderData[] =
    "crux.default_private_search_provider_data";

}  // namespace prefs

#endif  // CRUX_CHROMIUM_SRC_COMPONENTS_SEARCH_ENGINES_SEARCH_ENGINES_PREF_NAMES_H_
