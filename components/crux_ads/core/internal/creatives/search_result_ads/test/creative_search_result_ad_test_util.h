/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_SEARCH_RESULT_ADS_TEST_CREATIVE_SEARCH_RESULT_AD_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_SEARCH_RESULT_ADS_TEST_CREATIVE_SEARCH_RESULT_AD_TEST_UTIL_H_

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads::test {

mojom::CreativeSearchResultAdInfoPtr BuildCreativeSearchResultAd(
    bool use_random_uuids);
mojom::CreativeSearchResultAdInfoPtr BuildCreativeSearchResultAdWithConversion(
    bool use_random_uuids);

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_SEARCH_RESULT_ADS_TEST_CREATIVE_SEARCH_RESULT_AD_TEST_UTIL_H_
