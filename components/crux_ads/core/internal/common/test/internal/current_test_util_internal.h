/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_TEST_INTERNAL_CURRENT_TEST_UTIL_INTERNAL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_TEST_INTERNAL_CURRENT_TEST_UTIL_INTERNAL_H_

#include <string>

namespace crux_ads::test {

std::string GetUuidForCurrentTest();
std::string GetUuidForCurrentTestAndValue(const std::string& value);

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_TEST_INTERNAL_CURRENT_TEST_UTIL_INTERNAL_H_
