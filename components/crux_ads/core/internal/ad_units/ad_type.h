/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_AD_UNITS_AD_TYPE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_AD_UNITS_AD_TYPE_H_

#include <string_view>

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

// Returns a `mojom::AdType` value based on the string input.
mojom::AdType ToMojomAdType(std::string_view value);

// Returns a string constant for a given `mojom::AdType` value.
std::string_view ToString(mojom::AdType value);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_AD_UNITS_AD_TYPE_H_
