/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_UTILS_H_
#define CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_UTILS_H_

#include <optional>
#include <string_view>

namespace crux_origin {

// Returns whether the CruxOrigin feature flag is enabled.
bool IsCruxOriginFeatureEnabled();

// Returns whether CruxOrigin has been purchased by the current user.
// Also returns false if the feature flag is not enabled.
bool IsCruxOriginPurchased();

// Gets the correct crux_origin_pref_key
std::string GetCruxOriginPrefKey(std::string_view policy_key,
                                  std::optional<std::string_view> profile_id);

}  // namespace crux_origin

#endif  // CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_UTILS_H_
