/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_COMMON_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_VPN_COMMON_PREF_NAMES_H_

#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "build/build_config.h"

namespace crux_vpn {
namespace prefs {
inline constexpr char kManagedCruxVPNDisabled[] =
    "crux.crux_vpn.disabled_by_policy";
inline constexpr char kCruxVPNLocalStateMigrated[] =
    "crux.crux_vpn.migrated";
inline constexpr char kCruxVPNRootPref[] = "crux.crux_vpn";
inline constexpr char kCruxVPNShowButton[] = "crux.crux_vpn.show_button";
inline constexpr char kCruxVPNDeviceRegion[] =
    "crux.crux_vpn.device_region_name";

// For backward-compatibility, v1's selected region name is preserved.
// If user runs older crux with migrated profile, it could make crash as
// region data list v1 doesn't have entry for v2's selected region name.
// Retaining only this data only is sufficient for backward compatibility
// because region list and timezone data are fetched again as v2 data becomes
// invalid in old browser.
inline constexpr char kCruxVPNSelectedRegion[] =
    "crux.crux_vpn.selected_region_name";
inline constexpr char kCruxVPNSelectedRegionV2[] =
    "crux.crux_vpn.selected_region_name_v2";
inline constexpr char kCruxVPNRegionListVersion[] =
    "crux.crux_vpn.region_list_version";
#if BUILDFLAG(IS_WIN)
inline constexpr char kCruxVpnShowDNSPolicyWarningDialog[] =
    "crux.crux_vpn.show_dns_policy_warning_dialog";
inline constexpr char kCruxVPNShowNotificationDialog[] =
    "crux.crux_vpn.show_notification_dialog";
inline constexpr char kCruxVPNWireguardFallbackDialog[] =
    "crux.crux_vpn.show_wireguard_fallback_dialog";
#endif  // BUILDFLAG(IS_WIN)
#if BUILDFLAG(ENABLE_CRUX_VPN_WIREGUARD)
inline constexpr char kCruxVPNWireguardEnabled[] =
    "crux.crux_vpn.wireguard_enabled";
inline constexpr char kCruxVPNWireguardAllowLanTraffic[] =
    "crux.crux_vpn.wireguard_allow_lan_traffic";
#endif

#if BUILDFLAG(IS_MAC)
inline constexpr char kCruxVPNOnDemandEnabled[] =
    "crux.crux_vpn.on_demand_enabled";
#endif

inline constexpr char kCruxVPNSmartProxyRoutingEnabled[] =
    "crux.crux_vpn.smart_proxy_routing_enabled";

inline constexpr char kCruxVPNWireguardProfileCredentials[] =
    "crux.crux_vpn.wireguard.profile_credentials";
inline constexpr char kCruxVPNEnvironment[] = "crux.crux_vpn.env";
// Dict that has subscriber credential its expiration date.
inline constexpr char kCruxVPNSubscriberCredential[] =
    "crux.crux_vpn.subscriber_credential";
// Set the expiry of the last redeemed credential.
// Useful in case redemption fails and person uses all credentials.
inline constexpr char kCruxVPNLastCredentialExpiry[] =
    "crux.crux_vpn.last_credential_expiry";

// Time that session expired occurs.
inline constexpr char kCruxVPNSessionExpiredDate[] =
    "crux.crux_vpn.session_expired_date";

#if BUILDFLAG(IS_ANDROID)
inline constexpr char kCruxVPNPurchaseTokenAndroid[] =
    "crux.crux_vpn.purchase_token_android";
inline constexpr char kCruxVPNPackageAndroid[] =
    "crux.crux_vpn.package_android";
inline constexpr char kCruxVPNProductIdAndroid[] =
    "crux.crux_vpn.product_id_android";
#endif

inline constexpr char kCruxVPNFirstUseTime[] =
    "crux.crux_vpn.first_use_time";
inline constexpr char kCruxVPNLastUseTime[] = "crux.crux_vpn.last_use_time";
inline constexpr char kCruxVPNUsedSecondDay[] =
    "crux.crux_vpn.used_second_day";
inline constexpr char kCruxVPNDaysInMonthUsed[] =
    "crux.crux_vpn.days_in_month_used";
inline constexpr char kCruxVPNWidgetUsageWeeklyStorage[] =
    "crux.crux_vpn.widget_usage";
inline constexpr char kCruxVPNConnectedMinutesWeeklyStorage[] =
    "crux.crux_vpn.connected_minutes";

// Deprecated prefs. Should not be used in new code.
inline constexpr char kCruxVPNRegionList[] =
    "crux.crux_vpn.region_list";  // DEPRECATED
inline constexpr char kCruxVPNRegionListFetchedDate[] =
    "crux.crux_vpn.region_list_fetched_date";  // DEPRECATED
}  // namespace prefs

}  // namespace crux_vpn

#endif  // CRUX_COMPONENTS_CRUX_VPN_COMMON_PREF_NAMES_H_
