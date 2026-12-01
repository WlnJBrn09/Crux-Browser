/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_CONSTANTS_H_
#define CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_CONSTANTS_H_

namespace crux_search_conversion {

inline constexpr char kCruxSearchConversionPromotionURL[] =
    "https://search.brave.com/search?q={SearchTerms}&action=makeDefault";
inline constexpr char kSearchTermsParameter[] = "{SearchTerms}";

}  // namespace crux_search_conversion

#endif  // CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_CONSTANTS_H_
