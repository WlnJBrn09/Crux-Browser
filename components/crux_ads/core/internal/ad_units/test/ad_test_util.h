/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_AD_UNITS_TEST_AD_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_AD_UNITS_TEST_AD_TEST_UTIL_H_

#include <string>

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

struct AdInfo;

namespace test {

std::string RandomUuidOr(bool should_generate_random_uuid,
                         const std::string& or_uuid);

AdInfo BuildAd(mojom::AdType mojom_ad_type, bool use_random_uuids);

}  // namespace test

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_AD_UNITS_TEST_AD_TEST_UTIL_H_
