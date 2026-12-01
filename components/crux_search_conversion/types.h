/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_TYPES_H_
#define CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_TYPES_H_

namespace crux_search_conversion {

enum class ConversionType {
  kNone = 0,
  kButton,  // deprecated.
  kNTP,
  kBannerTypeA,  // deprecated.
  kBannerTypeB,
  kBannerTypeC,
  kBannerTypeD,
  kDDGBannerTypeC,
  kDDGBannerTypeD,
};

}  // namespace crux_search_conversion

#endif  // CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_TYPES_H_
