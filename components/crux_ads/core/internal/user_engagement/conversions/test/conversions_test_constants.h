/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_CONVERSIONS_TEST_CONVERSIONS_TEST_CONSTANTS_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_CONVERSIONS_TEST_CONVERSIONS_TEST_CONSTANTS_H_

namespace crux_ads::test {

// Default conversion.
inline constexpr char kMatchingUrlPattern[] = "https://foo.com/*";
inline constexpr char kAnotherMatchingUrlPattern[] = "https://qux.com/*/corge";
inline constexpr char kMismatchingUrlPattern[] =
    "https://www.grault.com/garply";

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_CONVERSIONS_TEST_CONVERSIONS_TEST_CONSTANTS_H_
