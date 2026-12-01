/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_COMMON_CRUX_VPN_UTILS_H_
#define CRUX_COMPONENTS_CRUX_VPN_COMMON_CRUX_VPN_UTILS_H_

#include <string>

#include "crux/components/crux_vpn/common/mojom/crux_vpn.mojom.h"
#include "build/build_config.h"

class GURL;
class PrefRegistrySimple;
class PrefService;
namespace user_prefs {
class PrefRegistrySyncable;
}  // namespace user_prefs

namespace version_info {
enum class Channel;
}  // namespace version_info

namespace crux_vpn {

std::string GetCruxVPNEntryName(version_info::Channel channel);
bool IsCruxVPNEnabled(PrefService* prefs);
bool IsCruxVPNFeatureEnabled();
bool IsCruxVPNDisabledByPolicy(PrefService* prefs);
std::string GetCruxVPNPaymentsEnv(const std::string& env);
std::string GetManageUrl(const std::string& env);
void MigrateVPNSettings(PrefService* profile_prefs, PrefService* local_prefs);
void RegisterLocalStatePrefs(PrefRegistrySimple* registry);
void RegisterLocalStatePrefsForMigration(PrefRegistrySimple* registry);
void MigrateLocalStatePrefs(PrefService* local_prefs);
void RegisterProfilePrefs(user_prefs::PrefRegistrySyncable* registry);
void RegisterAndroidProfilePrefs(PrefRegistrySimple* registry);
void ClearSubscriberCredential(PrefService* local_prefs);
bool IsCruxVPNWireguardEnabled(PrefService* local_state);
GURL GetManageURLForUIType(mojom::ManageURLType type, const GURL& manage_url);

#if BUILDFLAG(IS_WIN)
void EnableWireguardIfPossible(PrefService* local_prefs);
#endif  // BUILDFLAG(IS_WIN)
}  // namespace crux_vpn

#endif  // CRUX_COMPONENTS_CRUX_VPN_COMMON_CRUX_VPN_UTILS_H_
