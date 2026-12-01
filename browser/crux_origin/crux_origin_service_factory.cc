/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_origin/crux_origin_service_factory.h"

#include <string_view>

#include "base/check_is_test.h"
#include "base/containers/fixed_flat_map.h"
#include "base/containers/map_util.h"
#include "base/no_destructor.h"
#include "crux/browser/crux_origin/crux_origin_navigation.h"
#include "crux/browser/policy/crux_simple_policy_map.h"
#include "crux/browser/skus/skus_service_factory.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_origin/crux_origin_policy_manager.h"
#include "crux/components/crux_origin/crux_origin_service.h"
#include "crux/components/crux_origin/profile_id.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_talk/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/crux_wayback_machine/pref_names.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/local_ai/buildflags/buildflags.h"
#include "crux/components/p3a/pref_names.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "build/build_config.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/profiles/profile_selections.h"
#include "components/policy/core/browser/browser_policy_connector_base.h"

#if BUILDFLAG(ENABLE_TOR)
#include "crux/components/tor/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/speedreader_pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/components/crux_rewards/core/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/browser/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_TALK)
#include "crux/components/crux_talk/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_LOCAL_AI)
#include "crux/components/local_ai/core/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
#include "crux/components/playlist/core/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/components/email_aliases/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/components/psst/core/browser/pref_names.h"
#endif

namespace policy {
class PolicyService;
}

namespace policy {
class ChromeBrowserPolicyConnector;
}

namespace crux_origin {

// Defined in chromium_src/chrome/browser/profiles/profile.cc to avoid a
// circular dep on chrome/browser for the policy connector include.
policy::PolicyService* GetPolicyServiceFromProfile(Profile* profile);

policy::PolicyService* GetBrowserPolicyService() {
  if (!g_browser_process || !g_browser_process->browser_policy_connector()) {
    CHECK_IS_TEST();
    return nullptr;
  }

  auto* connector = reinterpret_cast<policy::BrowserPolicyConnectorBase*>(
      g_browser_process->browser_policy_connector());
  // Only get policy service if we have one already or not in testing mode
  if (connector->HasPolicyService()) {
    return connector->GetPolicyService();
  }
  return nullptr;
}

namespace {

// Define CruxOrigin-specific metadata for browser-level prefs
constexpr auto kCruxOriginBrowserMetadata =
    base::MakeFixedFlatMap<std::string_view,
                           CruxOriginServiceFactory::CruxOriginPrefMetadata>({

#if BUILDFLAG(ENABLE_TOR)
        // Tor preferences
        {tor::prefs::kTorDisabled,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             true,
             /*user_settable=*/false)},
#endif

        // Stats reporting
        {kStatsReportingEnabled,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             false,
             /*user_settable=*/true)},

        // P3A preferences
        {p3a::kP3AEnabled, CruxOriginServiceFactory::CruxOriginPrefMetadata(
                               false,
                               /*user_settable=*/true)},

#if BUILDFLAG(ENABLE_LOCAL_AI)
        // Local AI master switch — covers history embeddings and any future
        // on-device AI surfaces.
        {local_ai::prefs::kCruxLocalAIEnabled,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             false,
             /*user_settable=*/true)},
#endif
    });

// Define CruxOrigin-specific metadata for profile-level prefs
constexpr auto kCruxOriginProfileMetadata =
    base::MakeFixedFlatMap<std::string_view,
                           CruxOriginServiceFactory::CruxOriginPrefMetadata>({
        // Wayback Machine preferences
        {kCruxWaybackMachineEnabled,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             false,
             /*user_settable=*/true)},

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
        // Crux Rewards preferences
        {crux_rewards::prefs::kDisabledByPolicy,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             true,
             /*user_settable=*/false)},
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
        // Crux Wallet preferences
        {crux_wallet::kCruxWalletDisabledByPolicy,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             true,
             /*user_settable=*/false)},
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
        // AI Chat preferences
        {ai_chat::prefs::kEnabledByPolicy,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             false,
             /*user_settable=*/false)},
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
        // Speedreader preferences
        {speedreader::kSpeedreaderEnabled,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             false,
             /*user_settable=*/true)},
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
        // Playlist preferences
        {playlist::kPlaylistEnabledPref,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             false,
             /*user_settable=*/true)},
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
        // Crux News preferences
        {crux_news::prefs::kCruxNewsDisabledByPolicy,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             true,
             /*user_settable=*/false)},
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)

#if BUILDFLAG(ENABLE_CRUX_VPN)
        // Crux VPN preferences
        {crux_vpn::prefs::kManagedCruxVPNDisabled,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             true,
             /*user_settable=*/false)},
#endif

#if BUILDFLAG(ENABLE_CRUX_TALK)
        // Crux Talk preferences
        {crux_talk::prefs::kDisabledByPolicy,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             true,
             /*user_settable=*/false)},
#endif

#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
        // Web Discovery preferences
        {kWebDiscoveryEnabled,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             false,
             /*user_settable=*/true)},
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
        // Email Aliases preferences
        {email_aliases::prefs::kEmailAliasesEnabled,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             false,
             /*user_settable=*/false)},
#endif
#if BUILDFLAG(ENABLE_PSST)
        // PSST preferences
        {psst::prefs::kPsstEnabled,
         CruxOriginServiceFactory::CruxOriginPrefMetadata(
             false,
             /*user_settable=*/false)},
#endif
    });

}  // namespace

// static
CruxOriginService* CruxOriginServiceFactory::GetForProfile(Profile* profile) {
  return static_cast<CruxOriginService*>(
      GetInstance()->GetServiceForBrowserContext(profile, true));
}

// static
CruxOriginServiceFactory* CruxOriginServiceFactory::GetInstance() {
  static base::NoDestructor<CruxOriginServiceFactory> instance;
  return instance.get();
}

CruxOriginServiceFactory::CruxOriginServiceFactory()
    : ProfileKeyedServiceFactory(
          "CruxOriginService",
          ProfileSelections::BuildRedirectedInIncognito()) {
  DependsOn(skus::SkusServiceFactory::GetInstance());
  // This factory owns the lazy initialization of `CruxOriginPolicyManager`
  // (in `BuildServiceInstanceForBrowserContext`). Mark the manager as
  // expected-to-be-initialized as soon as the factory is registered so that
  // `CruxProfilePolicyProvider::IsInitializationComplete` knows to gate on
  // the manager actually finishing initialization. Without this gate
  // `CruxProvider`'s first `RefreshPolicies` (triggered by
  // `AdBlockOnlyModePolicyManager`'s `OnCruxPoliciesReady`, which fires at
  // process start) would flip `first_policies_loaded_` to true with an
  // empty Crux Origin bundle, and consumers of
  // `PolicyService::OnPolicyServiceInitialized` (notably
  // `AdsServiceImpl::MaybeStartBatAdsService`) would evaluate against a
  // managed pref store that does not yet reflect `CruxRewardsDisabled`.
  //
  // Upstream unit tests build `ProfilePolicyConnector` directly without
  // going through `EnsureBrowserContextKeyedServiceFactoriesBuilt()`, so this
  // factory's `GetInstance()` is never called in those tests, the flag stays
  // false, and `CruxProvider::IsInitializationComplete` short-circuits to
  // true to avoid blocking the upstream tests forever. The affected tests
  // are in `chrome/browser/policy/profile_policy_connector_unittest.cc`,
  // primarily the `ProfilePolicyConnectorTest.AffiliationMetrics_*`,
  // `LocalTestProviderUseAndRevert`, and `ChromeosPrimaryUserPoliciesProxied`
  // cases that use `PolicyServiceInitializedWaiter`.
  CruxOriginPolicyManager::GetInstance()->SetExpectedToBeInitialized();
}

CruxOriginServiceFactory::~CruxOriginServiceFactory() = default;

std::unique_ptr<KeyedService>
CruxOriginServiceFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
  Profile* profile = Profile::FromBrowserContext(context);

  // Lazy initialization of CruxOriginPolicyManager
  auto* policy_manager = CruxOriginPolicyManager::GetInstance();
  if (!policy_manager->IsInitialized()) {
    policy_manager->Init(GetBrowserPolicyDefinitions(),
                         GetProfilePolicyDefinitions(),
                         g_browser_process->local_state());
  }

  std::string profile_id = GetProfileId(profile->GetPath());
  return std::make_unique<CruxOriginService>(
      g_browser_process->local_state(), profile->GetPrefs(), profile_id,
      GetPolicyServiceFromProfile(profile), GetBrowserPolicyService(),
      std::make_unique<CruxOriginNavigationDelegate>(*profile));
}

bool CruxOriginServiceFactory::ServiceIsCreatedWithBrowserContext() const {
  return true;
}

// static
CruxOriginPolicyMap CruxOriginServiceFactory::GetBrowserPolicyDefinitions() {
  CruxOriginPolicyMap browser_policy_definitions;

  // Build browser-level preference definitions
  for (const auto& [policy_key, pref_name, type] :
       policy::kCruxSimplePolicyMap) {
    if (const auto* metadata =
            base::FindOrNull(kCruxOriginBrowserMetadata, pref_name)) {
      std::string crux_origin_pref_key = pref_name;

      browser_policy_definitions.emplace(
          policy_key, CruxOriginPolicyInfo(
                          pref_name, metadata->origin_default_value,
                          metadata->user_settable, crux_origin_pref_key));
    }
  }

  return browser_policy_definitions;
}

// static
CruxOriginPolicyMap CruxOriginServiceFactory::GetProfilePolicyDefinitions() {
  CruxOriginPolicyMap profile_policy_definitions;

  // Build profile-level preference definitions
  for (const auto& [policy_key, pref_name, type] :
       policy::kCruxSimplePolicyMap) {
    if (const auto* metadata =
            base::FindOrNull(kCruxOriginProfileMetadata, pref_name)) {
      std::string crux_origin_pref_key = pref_name;

      profile_policy_definitions.emplace(
          policy_key, CruxOriginPolicyInfo(
                          pref_name, metadata->origin_default_value,
                          metadata->user_settable, crux_origin_pref_key));
    }
  }

  return profile_policy_definitions;
}

}  // namespace crux_origin
