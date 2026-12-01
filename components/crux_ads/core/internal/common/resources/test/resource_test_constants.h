/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_RESOURCES_TEST_RESOURCE_TEST_CONSTANTS_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_RESOURCES_TEST_RESOURCE_TEST_CONSTANTS_H_

namespace crux_ads::test {

inline constexpr char kMissingResourceId[] = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx";
inline constexpr char kMalformedResourceId[] =
    "resources/components/malformed_resource_component";
inline constexpr char kUnsupportedVersionAntiTargetingResourceId[] =
    "resources/components/unsupported_version_anti_targeting_resource_component";
inline constexpr char kUnsupportedVersionPurchaseIntentResourceId[] =
    "resources/components/unsupported_version_purchase_intent_resource_component";

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_RESOURCES_TEST_RESOURCE_TEST_CONSTANTS_H_
