// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/perf/crux_perf_features_processor.h"

#include "base/command_line.h"
#include "base/task/sequenced_task_runner.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/browser/perf/crux_perf_switches.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_shields/core/browser/ad_block_component_service_manager.h"
#include "crux/components/crux_shields/core/browser/ad_block_service.h"
#include "crux/components/crux_shields/core/common/crux_shield_constants.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/common/chrome_switches.h"
#include "components/prefs/pref_service.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_service_factory.h"
#include "crux/components/crux_rewards/content/rewards_service.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/speedreader_pref_names.h"
#endif

namespace {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
void FakeCallback(crux_rewards::mojom::CreateRewardsWalletResult) {}
#endif

void EnableAdblockCookieList(base::WeakPtr<Profile> profile) {
  if (!profile) {
    return;
  }

  // Obtrusive cookie notices list in cosmetic filters.
  auto* component_service_manager =
      g_crux_browser_process->ad_block_service()->component_service_manager();
  if (!component_service_manager ||
      !component_service_manager->IsFilterListAvailable(
          crux_shields::kCookieListUuid)) {
    base::SequencedTaskRunner::GetCurrentDefault()->PostDelayedTask(
        FROM_HERE, base::BindOnce(&EnableAdblockCookieList, profile),
        base::Seconds(1));
    return;
  }

  component_service_manager->EnableFilterList(crux_shields::kCookieListUuid,
                                              true);
}

}  // namespace

namespace perf {

void MaybeEnableCruxFeaturesPrefsForPerfTesting(Profile* profile) {
  auto* cmd = base::CommandLine::ForCurrentProcess();
  if (!cmd->HasSwitch(switches::kEnableCruxFeaturesForPerfTesting) ||
      !cmd->HasSwitch(::switches::kUserDataDir)) {
    return;
  }

#if BUILDFLAG(ENABLE_CRUX_ADS)
  // Notification Ads
  profile->GetPrefs()->SetBoolean(crux_ads::prefs::kNotificationsEnabled,
                                  true);
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  // Crux news
  profile->GetPrefs()->SetBoolean(crux_news::prefs::kNewTabPageShowToday,
                                  true);
  profile->GetPrefs()->SetBoolean(crux_news::prefs::kCruxNewsOptedIn, true);
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
  // Speedreader - enable both the feature toggle and all-sites setting
  profile->GetPrefs()->SetBoolean(speedreader::kSpeedreaderEnabled, true);
  profile->GetPrefs()->SetBoolean(
      speedreader::kSpeedreaderAllowedForAllReadableSites, true);
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
  profile->GetPrefs()->SetTime(ai_chat::prefs::kLastAcceptedDisclaimer,
                               base::Time::Now());
  profile->GetPrefs()->SetBoolean(
      ai_chat::prefs::kCruxChatAutocompleteProviderEnabled, true);
#endif
}

void MaybeEnableCruxFeaturesServicesAndComponentsForPerfTesting(
    Profile* profile) {
  auto* cmd = base::CommandLine::ForCurrentProcess();
  if (!cmd->HasSwitch(switches::kEnableCruxFeaturesForPerfTesting) ||
      !cmd->HasSwitch(::switches::kUserDataDir)) {
    return;
  }

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  // Rewards
  auto* rewards_service =
      crux_rewards::RewardsServiceFactory::GetForProfile(profile);
  rewards_service->CreateRewardsWallet("US", base::BindOnce(&FakeCallback));
#endif

  // Adblock
  EnableAdblockCookieList(profile->GetWeakPtr());
}

}  // namespace perf
