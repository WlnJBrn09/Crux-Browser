/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_PREFS_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_PREFS_PREF_NAMES_H_

#include "crux/components/crux_ads/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_ADS));

namespace crux_ads::prefs {

// IMPORTANT: Prefs that need clearing should be prefixed with
// `crux.crux_ads`. `kSponsoredEnabled` is the exception; it records a user
// choice that must outlive ads data, so `ClearAdsPrefs` restores it.

// Ads prefs.
inline constexpr char kFirstRunAt[] = "crux.crux_ads.first_run_at";

inline constexpr char kGracePeriod[] = "crux.crux_ads.grace_period";

inline constexpr char kDiagnosticId[] = "crux.crux_ads.diagnostics.id";

inline constexpr char kNotificationsEnabled[] =
    "crux.crux_ads.notifications.enabled";
inline constexpr char kMaximumNotificationAdsPerHour[] =
    "crux.crux_ads.ads_per_hour";

inline constexpr char kSponsoredEnabled[] = "crux.crux_ads.sponsored.enabled";

inline constexpr char kShouldAllowSubdivisionTargeting[] =
    "crux.crux_ads.should_allow_ads_subdivision_targeting";
inline constexpr char kSubdivisionTargetingUserSelectedSubdivision[] =
    "crux.crux_ads.ads_subdivision_targeting_code";
inline constexpr char kSubdivisionTargetingAutoDetectedSubdivision[] =
    "crux.crux_ads.automatically_detected_ads_subdivision_targeting_code";

inline constexpr char kCatalogId[] = "crux.crux_ads.catalog_id";
inline constexpr char kCatalogVersion[] = "crux.crux_ads.catalog_version";
inline constexpr char kCatalogPing[] = "crux.crux_ads.catalog_ping";
inline constexpr char kCatalogLastUpdated[] =
    "crux.crux_ads.catalog_last_updated";

inline constexpr char kIssuerPing[] = "crux.crux_ads.issuer_ping";
inline constexpr char kIssuers[] = "crux.crux_ads.issuers";

inline constexpr char kNotificationAds[] = "crux.crux_ads.notification_ads";
inline constexpr char kServeAdAt[] = "crux.crux_ads.serve_ad_at";

inline constexpr char kNextPaymentTokenRedemptionAt[] =
    "crux.crux_ads.rewards.next_time_redemption_at";

inline constexpr char kAdReactions[] = "crux.crux_ads.reactions.ads";
inline constexpr char kSegmentReactions[] =
    "crux.crux_ads.reactions.segments";
inline constexpr char kSaveAds[] = "crux.crux_ads.reactions.saved_ads";
inline constexpr char kMarkedAsInappropriate[] =
    "crux.crux_ads.reactions.marked_as_inappropriate";

inline constexpr char kBrowserVersionNumber[] =
    "crux.crux_ads.browser_version_number";

// Ads service prefs.
inline constexpr char kShouldShowOnboardingNotification[] =
    "crux.crux_ads.should_show_my_first_ad_notification";

// Crux stats prefs.
inline constexpr char kEnabledForLastProfile[] =
    "crux.crux_ads.enabled_last_profile";
inline constexpr char kEverEnabledForAnyProfile[] =
    "crux.crux_ads.ever_enabled_any_profile";

// OHTTP prefs.
inline constexpr char kObliviousHttpKeyConfig[] =
    "crux.crux_ads.ohttp.key_config.public_key";
inline constexpr char kObliviousHttpKeyConfigExpiresAt[] =
    "crux.crux_ads.ohttp.key_config.expires_at";

// We don't prefix `crux.crux_ads` to this pref path because we don't want
// them cleared if the user clears ads data or resets Crux Rewards.
inline constexpr char kShouldShowSearchResultAdClickedInfoBar[] =
    "crux.search.search_result_ad.should_show_clicked_infobar";

}  // namespace crux_ads::prefs

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_PREFS_PREF_NAMES_H_
