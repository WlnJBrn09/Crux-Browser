/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_AD_UNITS_SEARCH_RESULT_AD_TEST_SEARCH_RESULT_AD_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_AD_UNITS_SEARCH_RESULT_AD_TEST_SEARCH_RESULT_AD_TEST_UTIL_H_

namespace crux_ads {

struct SearchResultAdInfo;

namespace test {

SearchResultAdInfo BuildSearchResultAd(bool use_random_uuids);

}  // namespace test

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_AD_UNITS_SEARCH_RESULT_AD_TEST_SEARCH_RESULT_AD_TEST_UTIL_H_
