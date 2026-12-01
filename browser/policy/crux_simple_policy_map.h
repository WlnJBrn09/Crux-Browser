/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_POLICY_CRUX_SIMPLE_POLICY_MAP_H_
#define CRUX_BROWSER_POLICY_CRUX_SIMPLE_POLICY_MAP_H_

#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_shields/core/common/pref_names.h"
#include "crux/components/crux_sync/crux_sync_prefs.h"
#include "crux/components/crux_talk/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/crux_wayback_machine/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/de_amp/common/pref_names.h"
#include "crux/components/debounce/core/common/pref_names.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/global_privacy_control/pref_names.h"
#include "crux/components/ipfs/buildflags/buildflags.h"
#include "crux/components/local_ai/buildflags/buildflags.h"
#include "crux/components/p3a/pref_names.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/query_filter/common/pref_names.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "build/build_config.h"
#include "components/policy/core/browser/configuration_policy_handler.h"
#include "components/policy/policy_constants.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/components/crux_rewards/core/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/components/tor/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/common/pref_names.h"
#endif

#if BUILDFLAG(DEPRECATE_IPFS)
#include "crux/components/ipfs/ipfs_prefs.h"  // nogncheck
#endif                                         // BUILDFLAG(DEPRECATE_IPFS)

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/speedreader_pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
#include "crux/components/crux_wayback_machine/pref_names.h"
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

inline constexpr PolicyToPreferenceMapEntry kCruxSimplePolicyMap[] = {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
    {policy::key::kCruxRewardsDisabled,
     crux_rewards::prefs::kDisabledByPolicy, base::Value::Type::BOOLEAN},
#endif
#if BUILDFLAG(ENABLE_CRUX_WALLET)
    {policy::key::kCruxWalletDisabled,
     crux_wallet::kCruxWalletDisabledByPolicy, base::Value::Type::BOOLEAN},
#endif
    {policy::key::kCruxShieldsDisabledForUrls,
     kManagedCruxShieldsDisabledForUrls, base::Value::Type::LIST},
    {policy::key::kCruxShieldsEnabledForUrls,
     kManagedCruxShieldsEnabledForUrls, base::Value::Type::LIST},
    {policy::key::kCruxSyncUrl, crux_sync::kCustomSyncServiceUrl,
     base::Value::Type::STRING},
#if BUILDFLAG(ENABLE_TOR)
    {policy::key::kTorDisabled, tor::prefs::kTorDisabled,
     base::Value::Type::BOOLEAN},
#endif
#if BUILDFLAG(ENABLE_CRUX_VPN)
    {policy::key::kCruxVPNDisabled, crux_vpn::prefs::kManagedCruxVPNDisabled,
     base::Value::Type::BOOLEAN},
#endif
#if BUILDFLAG(ENABLE_AI_CHAT)
    {policy::key::kCruxAIChatEnabled, ai_chat::prefs::kEnabledByPolicy,
     base::Value::Type::BOOLEAN},
#endif
#if BUILDFLAG(ENABLE_LOCAL_AI)
    {policy::key::kCruxLocalAIEnabled, local_ai::prefs::kCruxLocalAIEnabled,
     base::Value::Type::BOOLEAN},
#endif
    {policy::key::kCruxP3AEnabled, p3a::kP3AEnabled,
     base::Value::Type::BOOLEAN},
    {policy::key::kCruxStatsPingEnabled, kStatsReportingEnabled,
     base::Value::Type::BOOLEAN},
#if BUILDFLAG(ENABLE_PLAYLIST)
    {policy::key::kCruxPlaylistEnabled, playlist::kPlaylistEnabledPref,
     base::Value::Type::BOOLEAN},
#endif
#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
    {policy::key::kCruxWebDiscoveryEnabled, kWebDiscoveryEnabled,
     base::Value::Type::BOOLEAN},
#endif
#if BUILDFLAG(ENABLE_CRUX_NEWS)
    {policy::key::kCruxNewsDisabled,
     crux_news::prefs::kCruxNewsDisabledByPolicy, base::Value::Type::BOOLEAN},
#endif
#if BUILDFLAG(ENABLE_CRUX_TALK)
    {policy::key::kCruxTalkDisabled, crux_talk::prefs::kDisabledByPolicy,
     base::Value::Type::BOOLEAN},
#endif
#if BUILDFLAG(ENABLE_SPEEDREADER)
    {policy::key::kCruxSpeedreaderEnabled, speedreader::kSpeedreaderEnabled,
     base::Value::Type::BOOLEAN},
#endif
#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
    {policy::key::kCruxWaybackMachineEnabled, kCruxWaybackMachineEnabled,
     base::Value::Type::BOOLEAN},
#endif
#if BUILDFLAG(DEPRECATE_IPFS)
    {policy::key::kIPFSEnabled, ipfs::prefs::kIPFSEnabledByPolicy,
     base::Value::Type::BOOLEAN},
#endif  // BUILDFLAG(DEPRECATE_IPFS)
#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
    {policy::key::kEmailAliasesEnabled,
     email_aliases::prefs::kEmailAliasesEnabled, base::Value::Type::BOOLEAN},
#endif
#if BUILDFLAG(ENABLE_PSST)
    {policy::key::kPsstEnabled, psst::prefs::kPsstEnabled,
     base::Value::Type::BOOLEAN},
#endif
    {policy::key::kCruxReduceLanguageEnabled,
     crux_shields::prefs::kReduceLanguageEnabled, base::Value::Type::BOOLEAN},
    {policy::key::kCruxDeAmpEnabled, de_amp::kDeAmpPrefEnabled,
     base::Value::Type::BOOLEAN},
    {policy::key::kCruxDebouncingEnabled, debounce::prefs::kDebounceEnabled,
     base::Value::Type::BOOLEAN},
    {policy::key::kCruxTrackingQueryParametersFilteringEnabled,
     query_filter::kTrackingQueryParametersFilteringEnabled,
     base::Value::Type::BOOLEAN},
    {policy::key::kCruxGlobalPrivacyControlEnabled,
     global_privacy_control::kGlobalPrivacyControlEnabled,
     base::Value::Type::BOOLEAN},
};

}  // namespace policy

#endif  // CRUX_BROWSER_POLICY_CRUX_SIMPLE_POLICY_MAP_H_
