/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_vpn/common/crux_vpn_utils.h"

#include <utility>

#include "base/check.h"
#include "base/containers/fixed_flat_map.h"
#include "base/feature_list.h"
#include "base/notreached.h"
#include "base/strings/string_split.h"
#include "crux/components/crux_vpn/common/crux_vpn_constants.h"
#include "crux/components/crux_vpn/common/features.h"
#include "crux/components/crux_vpn/common/pref_names.h"
#include "crux/components/p3a_utils/feature_usage.h"
#include "crux/components/skus/browser/skus_utils.h"
#include "crux/components/skus/common/features.h"
#include "build/build_config.h"
#include "components/pref_registry/pref_registry_syncable.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/pref_service.h"
#include "components/version_info/channel.h"
#include "url/gurl.h"

namespace crux_vpn {

namespace {

void RegisterVPNLocalStatePrefs(PrefRegistrySimple* registry) {
#if !BUILDFLAG(IS_ANDROID)
  registry->RegisterIntegerPref(prefs::kCruxVPNRegionListVersion, 1);
  registry->RegisterStringPref(prefs::kCruxVPNDeviceRegion, "");
  registry->RegisterStringPref(prefs::kCruxVPNSelectedRegion, "");
  registry->RegisterStringPref(prefs::kCruxVPNSelectedRegionV2, "");
#endif
  registry->RegisterStringPref(prefs::kCruxVPNEnvironment,
                               skus::GetDefaultEnvironment());
  registry->RegisterStringPref(prefs::kCruxVPNWireguardProfileCredentials, "");
  registry->RegisterDictionaryPref(prefs::kCruxVPNRootPref);
  registry->RegisterDictionaryPref(prefs::kCruxVPNSubscriberCredential);
  registry->RegisterTimePref(prefs::kCruxVPNLastCredentialExpiry, {});
  registry->RegisterBooleanPref(prefs::kCruxVPNLocalStateMigrated, false);
  registry->RegisterTimePref(prefs::kCruxVPNSessionExpiredDate, {});
#if BUILDFLAG(ENABLE_CRUX_VPN_WIREGUARD)
  registry->RegisterBooleanPref(prefs::kCruxVPNWireguardEnabled, false);
  registry->RegisterBooleanPref(prefs::kCruxVPNWireguardAllowLanTraffic, true);
#endif
#if BUILDFLAG(IS_MAC)
  registry->RegisterBooleanPref(prefs::kCruxVPNOnDemandEnabled, false);
#endif
  registry->RegisterBooleanPref(prefs::kCruxVPNSmartProxyRoutingEnabled, true);
  registry->RegisterListPref(prefs::kCruxVPNWidgetUsageWeeklyStorage);
  registry->RegisterListPref(prefs::kCruxVPNConnectedMinutesWeeklyStorage);
}

#if !BUILDFLAG(IS_ANDROID)
// Region name map between v1 and v2. Some region from region list v2
// uses different name with v1. If previously selected region name
// uses different with v2, we can't proper region with it. So, map
// v1 name to v2's.
constexpr auto kV1ToV2Map =
    base::MakeFixedFlatMap<std::string_view, std::string_view>(
        {{"au-au", "ocn-aus"},      {"eu-at", "eu-at"},
         {"eu-be", "eu-be"},        {"sa-brazil", "sa-brz"},
         {"ca-east", "na-can"},     {"sa-cl", "sa-cl"},
         {"sa-colombia", "sa-co"},  {"eu-cr", "eu-cr"},
         {"eu-cz", "eu-cz"},        {"eu-dk", "eu-dk"},
         {"eu-fr", "eu-fr"},        {"eu-de", "eu-de"},
         {"eu-gr", "eu-gr"},        {"eu-ir", "eu-ie"},
         {"eu-italy", "eu-it"},     {"asia-jp", "asia-jp"},
         {"sa-mexico", "sa-mx"},    {"eu-nl", "eu-nl"},
         {"eu-pl", "eu-pl"},        {"eu-pt", "eu-pt"},
         {"eu-ro", "eu-ro"},        {"asia-sg", "asia-sg"},
         {"af-za", "af-za"},        {"eu-es", "eu-es"},
         {"eu-sweden", "eu-se"},    {"eu-ch", "eu-ch"},
         {"us-central", "na-usa"},  {"us-east", "na-usa"},
         {"us-mountain", "na-usa"}, {"us-north-west", "na-usa"},
         {"us-west", "na-usa"},     {"eu-ua", "eu-ua"},
         {"eu-en", "eu-en"}});

void MigrateFromV1ToV2(PrefService* local_prefs) {
  const auto selected_region_v1 =
      local_prefs->GetString(prefs::kCruxVPNSelectedRegion);
  // Don't need to migrate if user doesn't select region explicitly.
  // We'll pick proper region instead if not yet selected.
  if (selected_region_v1.empty()) {
    local_prefs->SetInteger(prefs::kCruxVPNRegionListVersion, 2);
    return;
  }

  // In this migration, selected region name is updated to matched v2's country
  // name.
  if (kV1ToV2Map.contains(selected_region_v1)) {
    local_prefs->SetString(prefs::kCruxVPNSelectedRegionV2,
                           kV1ToV2Map.at(selected_region_v1));
  }

  local_prefs->SetInteger(prefs::kCruxVPNRegionListVersion, 2);
}
#endif

}  // namespace

bool IsCruxVPNWireguardEnabled(PrefService* local_state) {
  if (!IsCruxVPNFeatureEnabled()) {
    return false;
  }

#if BUILDFLAG(ENABLE_CRUX_VPN_WIREGUARD)
  auto enabled = local_state->GetBoolean(prefs::kCruxVPNWireguardEnabled);
#if BUILDFLAG(IS_MAC)
  enabled = enabled && base::FeatureList::IsEnabled(
                           crux_vpn::features::kCruxVPNEnableWireguardForOSX);
#endif  // BUILDFLAG(IS_MAC)
  return enabled;
#else
  return false;
#endif
}

#if BUILDFLAG(IS_WIN)
void EnableWireguardIfPossible(PrefService* local_prefs) {
  auto* wireguard_enabled_pref =
      local_prefs->FindPreference(prefs::kCruxVPNWireguardEnabled);
  if (wireguard_enabled_pref && wireguard_enabled_pref->IsDefaultValue()) {
    local_prefs->SetBoolean(
        prefs::kCruxVPNWireguardEnabled,
        base::FeatureList::IsEnabled(features::kCruxVPNUseWireguardService));
  }
}
#endif  // BUILDFLAG(IS_WIN)

GURL GetManageURLForUIType(mojom::ManageURLType type, const GURL& manage_url) {
  CHECK(manage_url.is_valid());

  switch (type) {
    case mojom::ManageURLType::CHECKOUT: {
      std::string query = "intent=checkout&product=vpn";
      GURL::Replacements replacements;
      replacements.SetQueryStr(query);
      return manage_url.ReplaceComponents(replacements);
    }
    case mojom::ManageURLType::RECOVER: {
      std::string query = "intent=recover&product=vpn";
      GURL::Replacements replacements;
      replacements.SetQueryStr(query);
      return manage_url.ReplaceComponents(replacements);
    }
    case mojom::ManageURLType::PRIVACY:
      return GURL("https://brave.com/privacy/browser/#vpn");
    case mojom::ManageURLType::ABOUT:
      return GURL(crux_vpn::kAboutUrl);
    case mojom::ManageURLType::MANAGE:
      return manage_url;
    case mojom::ManageURLType::ABOUT_SMART_PROXY:
      return GURL(
          "https://support.brave.app/hc/en-us/articles/"
          "32105253704333-What-is-Smart-Proxy-Routing");
    default:
      break;
  }

  NOTREACHED();
}

void MigrateVPNSettings(PrefService* profile_prefs, PrefService* local_prefs) {
  if (local_prefs->GetBoolean(prefs::kCruxVPNLocalStateMigrated)) {
    return;
  }

  if (!profile_prefs->HasPrefPath(prefs::kCruxVPNRootPref)) {
    local_prefs->SetBoolean(prefs::kCruxVPNLocalStateMigrated, true);
    return;
  }
  base::DictValue obsolete_pref =
      profile_prefs->GetDict(prefs::kCruxVPNRootPref).Clone();
  base::DictValue result;
  if (local_prefs->HasPrefPath(prefs::kCruxVPNRootPref)) {
    result = local_prefs->GetDict(prefs::kCruxVPNRootPref).Clone();
    auto& result_dict = result;
    result_dict.Merge(std::move(obsolete_pref));
  } else {
    result = std::move(obsolete_pref);
  }
  // Do not migrate crux_vpn::prefs::kCruxVPNShowButton, we want it to be
  // inside the profile preferences.
  auto tokens =
      base::SplitString(crux_vpn::prefs::kCruxVPNShowButton, ".",
                        base::TRIM_WHITESPACE, base::SPLIT_WANT_NONEMPTY);
  if (result.FindBool(tokens.back())) {
    result.Remove(tokens.back());
  }
  local_prefs->Set(prefs::kCruxVPNRootPref, base::Value(std::move(result)));
  local_prefs->SetBoolean(prefs::kCruxVPNLocalStateMigrated, true);

  bool show_button =
      profile_prefs->GetBoolean(crux_vpn::prefs::kCruxVPNShowButton);
  profile_prefs->ClearPref(prefs::kCruxVPNRootPref);
  // Set kCruxVPNShowButton back, it is only one per profile preference for
  // now.
  profile_prefs->SetBoolean(crux_vpn::prefs::kCruxVPNShowButton, show_button);
}

bool IsCruxVPNDisabledByPolicy(PrefService* prefs) {
  DCHECK(prefs);
  return prefs->FindPreference(prefs::kManagedCruxVPNDisabled) &&
  // Need to investigate more about this.
  // IsManagedPreference() gives false on macOS when it's configured by
  // "defaults write com.brave.Browser.beta CruxVPNDisabled -bool true".
  // As kManagedCruxVPNDisabled is false by default and only can be set
  // by policy, I think skipping this condition checking will be fine.
#if !BUILDFLAG(IS_MAC)
         prefs->IsManagedPreference(prefs::kManagedCruxVPNDisabled) &&
#endif
         prefs->GetBoolean(prefs::kManagedCruxVPNDisabled);
}

bool IsCruxVPNFeatureEnabled() {
  return base::FeatureList::IsEnabled(crux_vpn::features::kCruxVPN) &&
         base::FeatureList::IsEnabled(skus::features::kSkusFeature);
}

bool IsCruxVPNEnabled(PrefService* prefs) {
  return !IsCruxVPNDisabledByPolicy(prefs) && IsCruxVPNFeatureEnabled();
}

std::string GetCruxVPNEntryName(version_info::Channel channel) {
  constexpr char kCruxVPNEntryName[] = "CruxVPN";

  const std::string entry_name(kCruxVPNEntryName);
  switch (channel) {
    case version_info::Channel::UNKNOWN:
      return entry_name + "Development";
    case version_info::Channel::CANARY:
      return entry_name + "Nightly";
    case version_info::Channel::DEV:
      return entry_name + "Dev";
    case version_info::Channel::BETA:
      return entry_name + "Beta";
    case version_info::Channel::STABLE:
      return entry_name;
    default:
      return entry_name;
  }
}

std::string GetManageUrl(const std::string& env) {
  if (env == skus::kEnvProduction) {
    return crux_vpn::kManageUrlProd;
  }
  if (env == skus::kEnvStaging) {
    return crux_vpn::kManageUrlStaging;
  }
  if (env == skus::kEnvDevelopment) {
    return crux_vpn::kManageUrlDev;
  }

  NOTREACHED() << "All env handled above.";
}

// On desktop, the environment is tied to SKUs because you would purchase it
// from `account.brave.com` (or similar, based on env). The credentials for VPN
// will always be in the same environment as the SKU environment.
//
// When the vendor receives a credential from us during auth, it also includes
// the environment. The vendor then can do a lookup using Payment Service.
std::string GetCruxVPNPaymentsEnv(const std::string& env) {
  // Use same string as payment env.
  return env;
}

void RegisterProfilePrefs(user_prefs::PrefRegistrySyncable* registry) {
  registry->RegisterBooleanPref(prefs::kManagedCruxVPNDisabled, false);
  registry->RegisterDictionaryPref(prefs::kCruxVPNRootPref);
  registry->RegisterBooleanPref(prefs::kCruxVPNShowButton, true);
#if BUILDFLAG(IS_WIN)
  registry->RegisterBooleanPref(prefs::kCruxVPNShowNotificationDialog, true);
  registry->RegisterBooleanPref(prefs::kCruxVPNWireguardFallbackDialog, true);
#endif
#if BUILDFLAG(IS_ANDROID)
  registry->RegisterStringPref(prefs::kCruxVPNPurchaseTokenAndroid, "");
  registry->RegisterStringPref(prefs::kCruxVPNPackageAndroid, "");
  registry->RegisterStringPref(prefs::kCruxVPNProductIdAndroid, "");
#endif
}

void RegisterLocalStatePrefs(PrefRegistrySimple* registry) {
  p3a_utils::RegisterFeatureUsagePrefs(
      registry, prefs::kCruxVPNFirstUseTime, prefs::kCruxVPNLastUseTime,
      prefs::kCruxVPNUsedSecondDay, prefs::kCruxVPNDaysInMonthUsed, nullptr);
  RegisterVPNLocalStatePrefs(registry);
}

void RegisterLocalStatePrefsForMigration(PrefRegistrySimple* registry) {
#if !BUILDFLAG(IS_ANDROID)
  // Added 02/2026
  registry->RegisterListPref(prefs::kCruxVPNRegionList);
  registry->RegisterTimePref(prefs::kCruxVPNRegionListFetchedDate, {});
#endif
}

void MigrateLocalStatePrefs(PrefService* local_prefs) {
#if !BUILDFLAG(IS_ANDROID)
  const int current_version =
      local_prefs->GetInteger(prefs::kCruxVPNRegionListVersion);
  if (current_version == 1) {
    MigrateFromV1ToV2(local_prefs);
  }

  // Added 02/2026
  local_prefs->ClearPref(prefs::kCruxVPNRegionList);
  local_prefs->ClearPref(prefs::kCruxVPNRegionListFetchedDate);
#endif
}

void ClearSubscriberCredential(PrefService* local_prefs) {
  local_prefs->ClearPref(prefs::kCruxVPNSubscriberCredential);
}

}  // namespace crux_vpn
