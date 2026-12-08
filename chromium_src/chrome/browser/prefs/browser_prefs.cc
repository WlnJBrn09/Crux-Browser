/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "base/check.h"
#include "base/files/file_path.h"
#include "crux/browser/crux_local_state_prefs.h"
#include "crux/browser/crux_profile_prefs.h"
#include "crux/browser/crux_stats/buildflags.h"
#include "crux/browser/misc_metrics/fingerprint_frequency_metrics.h"
#include "crux/browser/misc_metrics/uptime_monitor_impl.h"
#include "crux/browser/translate/crux_translate_prefs_migration.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_account/prefs.h"
#include "crux/components/crux_adaptive_captcha/prefs_util.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_search/browser/backup_results_metrics.h"
#include "crux/components/crux_search_conversion/p3a.h"
#include "base/strings/strcat.h"
#include "crux/components/crux_shields/core/browser/ad_block_service.h"
#include "crux/components/crux_shields/core/browser/crux_shields_p3a.h"
#include "crux/components/crux_shields/core/common/crux_shield_constants.h"
#include "crux/components/crux_sync/crux_sync_prefs.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/ipfs/ipfs_prefs.h"
#include "crux/components/l10n/common/prefs.h"
#include "crux/components/ntp_background_images/browser/ntp_background_images_service.h"
#include "crux/components/ntp_background_images/buildflags/buildflags.h"
#include "crux/components/ntp_background_images/common/view_counter_pref_registry.h"
#include "crux/components/omnibox/browser/crux_omnibox_prefs.h"
#include "crux/components/p3a/metric_log_store.h"
#include "crux/components/p3a/rotation_scheduler.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "chrome/common/pref_names.h"
#include "components/gcm_driver/gcm_buildflags.h"
#include "components/prefs/pref_service.h"
#include "extensions/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
#include "crux/browser/crux_stats/crux_stats_updater.h"
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/browser/model_service.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/components/crux_ads/core/public/prefs/obsolete_pref_util.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/browser/crux_news_p3a.h"
#include "crux/components/crux_news/common/p3a_pref_names.h"
#include "crux/components/crux_news/common/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_prefs_util.h"
#endif

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/bookmark/bookmark_helper.h"
#include "components/bookmarks/common/bookmark_pref_names.h"
#include "crux/browser/ui/webui/crux_new_tab_page_refresh/new_tab_page_initializer.h"
#include "crux/browser/ui/webui/crux_welcome_page/crux_welcome_page_prefs.h"

// Defined in //crux/browser/ui:crux_tab_prefs, linked through
// //crux/browser:core.
namespace crux_tabs {
void MigrateCruxProfilePrefs(PrefService* prefs);
void MaybeApplyVerticalTabMigrationTestingOverride(PrefService* prefs);
}  // namespace crux_tabs
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/browser/keyring_service.h"
#include "crux/components/crux_wallet/browser/pref_names.h"
#include "crux/components/decentralized_dns/core/utils.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/components/tor/pref_names.h"
#include "crux/components/tor/tor_profile_service.h"
#include "crux/components/tor/tor_utils.h"
#endif

#if !BUILDFLAG(USE_GCM_FROM_PLATFORM)
#include "crux/browser/gcm_driver/crux_gcm_utils.h"
#endif

#if BUILDFLAG(ENABLE_CUSTOM_BACKGROUND)
#include "crux/browser/ntp_background/ntp_background_prefs.h"
#endif

#if defined(TOOLKIT_VIEWS)
#include "crux/components/sidebar/browser/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/speedreader_pref_migration.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/components/psst/core/browser/pref_names.h"
#endif

#if !BUILDFLAG(ENABLE_EXTENSIONS)
// CHROMIUM_SRC_NOLINT
#define CHROME_BROWSER_WEB_APPLICATIONS_WEB_APP_PROVIDER_H_
#endif  // !BUILDFLAG(ENABLE_EXTENSIONS)

namespace {

// Runs before the upstream body of MigrateObsoleteProfilePrefs().
// BEGIN_MIGRATE_OBSOLETE_PROFILE_PREFS
void MigrateObsoleteCruxProfilePrefsBeforeChromium(
    PrefService* profile_prefs) {
  DCHECK(profile_prefs);

#if !BUILDFLAG(USE_GCM_FROM_PLATFORM)
  // Added 02/2020.
  // Must run before Chromium's migration: it moves a Chromium pref into a
  // Crux one.
  gcm::MigrateGCMPrefs(profile_prefs);
#endif

#if !BUILDFLAG(IS_ANDROID)
  // Added 06/2025.
  // Must run before Chromium's migration: it moves a Chromium pref into a
  // Crux one.
  crux_welcome_page::prefs::MigratePrefs(profile_prefs);
#endif  // !BUILDFLAG(IS_ANDROID)
}

// Crux has no Shields UI: Shields settings are fixed at their defaults on
// every site, so any stored default or per-site override is dropped.
void ClearShieldsContentSettings(PrefService* profile_prefs) {
  for (const char* type :
       {crux_shields::kAds, crux_shields::kCosmeticFiltering,
        crux_shields::kTrackers, crux_shields::kHTTPUpgradableResources,
        crux_shields::kHTTPSUpgrades, crux_shields::kFingerprintingV2,
        crux_shields::kCruxShields, crux_shields::kReferrers,
        crux_shields::kCookies, crux_shields::kCruxAutoShred,
        "crux_remember_1p_storage"}) {
    for (const char* prefix : {"profile.content_settings.exceptions.",
                               "profile.default_content_setting_values."}) {
      const std::string path = base::StrCat({prefix, type});
      if (profile_prefs->FindPreference(path)) {
        profile_prefs->ClearPref(path);
      }
    }
  }
}

// Runs after the upstream body of MigrateObsoleteProfilePrefs().
void MigrateObsoleteCruxProfilePrefsAfterChromium(
    PrefService* profile_prefs,
    const base::FilePath& profile_path) {
  crux_sync::MigrateCruxSyncPrefs(profile_prefs);
  ClearShieldsContentSettings(profile_prefs);

#if !BUILDFLAG(IS_ANDROID)
  // Added 12/2026: the bookmark bar is now shown by default; profiles made
  // while it was hidden by default get the new default once.
  if (!profile_prefs->GetBoolean(kBookmarkBarShownByDefaultMigrated)) {
    profile_prefs->ClearPref(bookmarks::prefs::kShowBookmarkBar);
    profile_prefs->ClearPref(bookmarks::prefs::kBookmarkBarVisibilityState);
    profile_prefs->SetBoolean(kBookmarkBarShownByDefaultMigrated, true);
  }
#endif

#if !BUILDFLAG(IS_ANDROID)
  // Added 10/2022
  profile_prefs->ClearPref(kDefaultBrowserLaunchingCount);
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS)
  profile_prefs->ClearPref(kCruxSearchVisitCount);
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  crux_wallet::MigrateObsoleteProfilePrefs(profile_prefs);
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  // Added 05/2021
  profile_prefs->ClearPref(crux_news::prefs::kCruxNewsIntroDismissed);
#endif
  // Added 07/2021
  profile_prefs->ClearPref(prefs::kNetworkPredictionOptions);

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  // Added 01/2022
  crux_rewards::MigrateObsoleteProfilePrefs(profile_prefs);
#endif

  // Added 05/2022
  translate::ClearMigrationCruxProfilePrefs(profile_prefs);

  // Added 06/2022
#if BUILDFLAG(ENABLE_CUSTOM_BACKGROUND)
  NTPBackgroundPrefs(profile_prefs).MigrateOldPref();
#endif

  // Added 24/11/2022: https://github.com/brave/brave-core/pull/16027
#if !BUILDFLAG(IS_IOS) && !BUILDFLAG(IS_ANDROID)
  profile_prefs->ClearPref(kFTXAccessToken);
  profile_prefs->ClearPref(kFTXOauthHost);
  profile_prefs->ClearPref(kFTXNewTabPageShowFTX);
  profile_prefs->ClearPref(kCryptoDotComNewTabPageShowCryptoDotCom);
  profile_prefs->ClearPref(kCryptoDotComHasBoughtCrypto);
  profile_prefs->ClearPref(kCryptoDotComHasInteracted);
  profile_prefs->ClearPref(kGeminiAccessToken);
  profile_prefs->ClearPref(kGeminiRefreshToken);
  profile_prefs->ClearPref(kNewTabPageShowGemini);
#endif

  // Added 24/11/2022: https://github.com/brave/brave-core/pull/16027
#if !BUILDFLAG(IS_IOS)
  profile_prefs->ClearPref(kBinanceAccessToken);
  profile_prefs->ClearPref(kBinanceRefreshToken);
  profile_prefs->ClearPref(kNewTabPageShowBinance);
  profile_prefs->ClearPref(kCruxSuggestedSiteSuggestionsEnabled);
#endif

  // Added 03/2024
#if BUILDFLAG(ENABLE_TOR)
  profile_prefs->ClearPref(tor::prefs::kAutoOnionRedirect);

  tor::TorProfileService::MigrateObsoleteProfilePrefs(profile_prefs);
#endif

#if defined(TOOLKIT_VIEWS)
  // Added May 2023
  if (profile_prefs->GetBoolean(sidebar::kSidebarAlignmentChangedTemporarily)) {
    // If temporarily changed, it means sidebar is set to right.
    // Just clear alignment prefs as default alignment is changed to right.
    profile_prefs->ClearPref(prefs::kSidePanelHorizontalAlignment);
  }

  profile_prefs->ClearPref(sidebar::kSidebarAlignmentChangedTemporarily);

  // Added 2026-06
  profile_prefs->ClearPref(sidebar::kSidePanelWidth);
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  crux_news::p3a::prefs::MigrateObsoleteProfileNewsMetricsPrefs(profile_prefs);
#endif

  // Added 2023-09
  ntp_background_images::MigrateObsoleteProfilePrefs(profile_prefs);

#if BUILDFLAG(ENABLE_CRUX_ADS)
  // Added 2023-11
  crux_ads::MigrateObsoleteProfilePrefs(profile_prefs);
#endif

  crux_shields::MigrateObsoleteProfilePrefs(profile_prefs);

#if !BUILDFLAG(IS_ANDROID)
  // Added 2024-01
  crux_tabs::MigrateCruxProfilePrefs(profile_prefs);
  // Dev/QA override for vertical tab migration testing
  crux_tabs::MaybeApplyVerticalTabMigrationTestingOverride(profile_prefs);
#endif  // !BUILDFLAG(IS_ANDROID)

  // Added 2024-04
#if BUILDFLAG(ENABLE_AI_CHAT)
  ai_chat::ModelService::MigrateProfilePrefs(profile_prefs);
#endif

  // Added 2024-05
  ipfs::ClearDeprecatedIpfsPrefs(profile_prefs);

  // Added 2024-07
  profile_prefs->ClearPref(kHangoutsEnabled);

  // Added 2024-10
  crux_adaptive_captcha::MigrateObsoleteProfilePrefs(profile_prefs);

#if BUILDFLAG(IS_ANDROID)
  // Added 27/11/2024: https://github.com/brave/brave-core/pull/26719
  profile_prefs->ClearPref(kSafetynetCheckFailed);
  profile_prefs->ClearPref(kSafetynetStatus);
#endif  // BUILDFLAG(IS_ANDROID)

  // Added 2025-05
#if !BUILDFLAG(IS_IOS) && !BUILDFLAG(IS_ANDROID)
  profile_prefs->ClearPref(kWebTorrentEnabled);
#endif

  // Added 2025-08 - Speedreader preference migration
#if BUILDFLAG(ENABLE_SPEEDREADER)
  speedreader::MigrateObsoleteProfilePrefs(profile_prefs);
#endif

  // Added 2026-03
#if !BUILDFLAG(IS_ANDROID)
  crux_new_tab_page_refresh::NewTabPageInitializer::MigrateProfilePrefs(
      profile_prefs);
#endif

  // Added 2026-05
  // Migration of social media blocking preferences in
  // `crux_shields::AdBlockPrefService`, which requires access to local
  // state and distinguishing between system/regular profiles.

  // Added 2026-06
  crux_account::prefs::MigrateObsoleteProfilePrefs(profile_prefs);

  // Added 2026-06
  profile_prefs->ClearPref(kTabsSearchShow);

  // Added 2026-09
#if !BUILDFLAG(IS_ANDROID)
  crux::MigrateBookmarkState(profile_prefs);
#endif

  // Added 2026-11
#if BUILDFLAG(ENABLE_PSST)
  profile_prefs->ClearPref(psst::prefs::kPsstInfobarShownCounter);
  profile_prefs->ClearPref(psst::prefs::kPsstInfobarDeclineCounter);
#endif

  // END_MIGRATE_OBSOLETE_PROFILE_PREFS
}

// Runs after the upstream body of MigrateObsoleteLocalStatePrefs().
// BEGIN_MIGRATE_OBSOLETE_LOCAL_STATE_PREFS
void MigrateObsoleteCruxLocalStatePrefsAfterChromium(
    PrefService* local_state) {
#if BUILDFLAG(ENABLE_TOR)
  // Added 4/2021.
  tor::MigrateLastUsedProfileFromLocalStatePrefs(local_state);
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  decentralized_dns::MigrateObsoleteLocalStatePrefs(local_state);
#endif

#if !BUILDFLAG(IS_ANDROID)
  // Added 10/2022
  local_state->ClearPref(kDefaultBrowserPromptEnabled);
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
  // Added 09/2024
  crux_vpn::MigrateLocalStatePrefs(local_state);
#endif

  misc_metrics::UptimeMonitorImpl::MigrateObsoletePrefs(local_state);
  misc_metrics::FingerprintFrequencyMetrics::MigrateObsoletePrefs(local_state);
  crux_search::BackupResultsMetrics::MigrateObsoleteLocalStatePrefs(
      local_state);
  crux_search_conversion::p3a::MigrateObsoleteLocalStatePrefs(local_state);
  crux_shields::MigrateObsoletePrefsForAdBlockService(local_state);
#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
  crux_stats::MigrateObsoleteLocalStatePrefs(local_state);
#endif
  crux_l10n::MigrateObsoleteLocalStatePrefs(local_state);
  p3a::MetricLogStore::MigrateObsoleteLocalStatePrefs(local_state);
  p3a::RotationScheduler::MigrateObsoleteLocalStatePrefs(local_state);
#if BUILDFLAG(ENABLE_CRUX_ADS)
  crux_ads::MigrateObsoleteLocalStatePrefs(local_state);
#endif
  ntp_background_images::NTPBackgroundImagesService::
      MigrateObsoleteLocalStatePrefs(local_state);
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  crux_wallet::MigrateObsoleteLocalStatePrefs(local_state);
#endif
  // END_MIGRATE_OBSOLETE_LOCAL_STATE_PREFS
}

}  // namespace

#include <chrome/browser/prefs/browser_prefs.cc>

#if !BUILDFLAG(ENABLE_EXTENSIONS)
#undef CHROME_BROWSER_WEB_APPLICATIONS_WEB_APP_PROVIDER_H_
#endif  // !BUILDFLAG(ENABLE_EXTENSIONS)
