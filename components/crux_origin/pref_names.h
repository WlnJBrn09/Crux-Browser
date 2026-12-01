/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ORIGIN_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_ORIGIN_PREF_NAMES_H_

#include "base/component_export.h"
#include "build/build_config.h"

class PrefRegistrySimple;

namespace crux_origin {

// Base key for all profile-scoped CruxOrigin policy preferences in local state
inline constexpr char kCruxOriginPolicies[] = "crux.crux_origin.policies";

// Whether the user has validated their Crux Origin purchase at startup.
// Stored in local state so the startup dialog doesn't re-show every launch.
inline constexpr char kOriginPurchaseValidated[] =
    "crux.origin.purchase_validated";

// Whether Origin policies were being enforced in the previous session.
// Set to true by CruxOriginService when a purchase is confirmed,
// read at next startup to distinguish existing purchasers from new ones.
inline constexpr char kOriginPoliciesWereEnforced[] =
    "crux.origin.policies_were_enforced";

#if BUILDFLAG(IS_LINUX)
// Whether the user accepted the Linux free tier without purchasing.
// Stored in local state so the startup dialog doesn't re-show, but
// distinct from kOriginPurchaseValidated so we know they haven't paid.
inline constexpr char kOriginFreeTierAccepted[] =
    "crux.origin.free_tier_accepted";
#endif

namespace prefs {

#if BUILDFLAG(IS_ANDROID)
inline constexpr char kCruxOriginSubscriptionActiveAndroid[] =
    "crux.origin.subscription_active_android";
inline constexpr char kCruxOriginPurchaseTokenAndroid[] =
    "crux.origin.purchase_token_android";
inline constexpr char kCruxOriginPackageNameAndroid[] =
    "crux.origin.package_name_android";
inline constexpr char kCruxOriginProductIdAndroid[] =
    "crux.origin.product_id_android";
inline constexpr char kCruxOriginOrderIdAndroid[] =
    "crux.origin.order_id_android";
inline constexpr char kCruxOriginSubscriptionLinkStatusAndroid[] =
    "crux.origin.subscription_link_status_android";
#endif

void RegisterProfilePrefs(PrefRegistrySimple* registry);

}  // namespace prefs
}  // namespace crux_origin

#endif  // CRUX_COMPONENTS_CRUX_ORIGIN_PREF_NAMES_H_
