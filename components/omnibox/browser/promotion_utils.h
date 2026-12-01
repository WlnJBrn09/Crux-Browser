/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_OMNIBOX_BROWSER_PROMOTION_UTILS_H_
#define CRUX_COMPONENTS_OMNIBOX_BROWSER_PROMOTION_UTILS_H_


class AutocompleteInput;
class AutocompleteResult;
struct AutocompleteMatch;

namespace crux_search_conversion {
enum class ConversionType;
}  // namespace crux_search_conversion

// Exposed for testing.
void SortCruxSearchPromotionMatch(AutocompleteResult* result);

// True when |match| is the crux search conversion promotion match for |input|.
bool IsCruxSearchPromotionMatch(const AutocompleteMatch& match);

crux_search_conversion::ConversionType GetConversionTypeFromMatch(
    const AutocompleteMatch& match);
void SetConversionTypeToMatch(crux_search_conversion::ConversionType type,
                              AutocompleteMatch* match);

#endif  // CRUX_COMPONENTS_OMNIBOX_BROWSER_PROMOTION_UTILS_H_
