/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_local_state_prefs.h"

#include <string>

#include "base/values.h"
#include "crux/browser/crux_search/backup_results_service_impl.h"
#include "crux/browser/crux_stats/buildflags.h"
#include "crux/browser/metrics/buildflags/buildflags.h"
#include "crux/browser/metrics/metrics_reporting_util.h"
#include "crux/browser/misc_metrics/fingerprint_frequency_metrics.h"
#include "crux/browser/misc_metrics/process_misc_metrics.h"
#include "crux/browser/misc_metrics/uptime_monitor_impl.h"
#include "crux/browser/search_engines/search_engine_tracker.h"
#include "crux/browser/updater/buildflags.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_origin/crux_origin_prefs.h"
#include "crux/components/crux_referrals/browser/crux_referrals_service.h"
#include "crux/components/crux_search/browser/backup_results_metrics.h"
#include "crux/components/crux_search/common/pref_names.h"
#include "crux/components/crux_search_conversion/p3a.h"
#include "crux/components/crux_shields/core/browser/ad_block_service.h"
#include "crux/components/crux_shields/core/browser/crux_shields_p3a.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/l10n/common/prefs.h"
#include "crux/components/local_ai/buildflags/buildflags.h"
#include "crux/components/misc_metrics/general_browser_usage.h"
#include "crux/components/misc_metrics/page_metrics.h"
#include "crux/components/misc_metrics/privacy_hub_metrics.h"
#include "crux/components/misc_metrics/quick_search_metrics.h"
#include "crux/components/ntp_background_images/browser/ntp_background_images_service.h"
#include "crux/components/ntp_background_images/common/view_counter_pref_registry.h"
#include "crux/components/p3a/metric_log_store.h"
#include "crux/components/p3a/p3a_service.h"
#include "crux/components/p3a/rotation_scheduler.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/skus/browser/skus_utils.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "build/build_config.h"
#include "chrome/common/pref_names.h"
#include "components/metrics/metrics_pref_names.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/webui/chrome_urls/pref_names.h"
#include "third_party/widevine/cdm/buildflags.h"

#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
#include "crux/browser/crux_stats/crux_stats_updater.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
#include "crux/browser/playlist/playlist_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/browser/ai_chat_metrics.h"
#include "crux/components/ai_chat/core/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/crux_ads/analytics/p3a/crux_stats_helper.h"
#include "crux/components/crux_ads/core/public/prefs/obsolete_pref_util.h"
#include "crux/components/crux_ads/core/public/prefs/pref_registry.h"
#endif

#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_ANDROID)
#include "crux/browser/day_zero_browser_ui_expt/day_zero_browser_ui_expt_manager.h"
#endif

#if BUILDFLAG(ENABLE_LOCAL_AI)
#include "crux/components/local_ai/core/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/components/tor/tor_profile_service.h"
#endif

#include "crux/browser/ui/webui/new_tab_page/crux_new_tab_message_handler.h"

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/p3a/p3a_core_metrics.h"
#include "crux/browser/search_engines/pref_names.h"
#include "crux/browser/themes/crux_dark_mode_utils.h"
#include "crux/browser/ui/whats_new/whats_new_util.h"
#include "chrome/browser/first_run/first_run.h"
#endif  // !BUILDFLAG(IS_ANDROID)

#if defined(TOOLKIT_VIEWS)
#include "crux/browser/onboarding/onboarding_tab_helper.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/components/sidebar/browser/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#endif

#if BUILDFLAG(ENABLE_WEB_DISCOVERY_NATIVE)
#include "crux/components/web_discovery/browser/web_discovery_service.h"
#endif

#if BUILDFLAG(ENABLE_WIDEVINE)
#include "crux/browser/widevine/widevine_utils.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/speedreader_service.h"
#endif

#if BUILDFLAG(IS_WIN)
#include "crux/components/windows_recall/windows_recall.h"
#endif

#if BUILDFLAG(ENABLE_OMAHA4)
#include "crux/browser/updater/updater_p3a.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/browser/pref_names.h"
#include "crux/components/decentralized_dns/core/utils.h"
#endif

#if !BUILDFLAG(IS_IOS)
#include "crux/components/crux_shields/core/common/pref_names.h"
#endif

namespace crux {

void RegisterLocalStatePrefsForMigration(PrefRegistrySimple* registry) {
#if !BUILDFLAG(IS_ANDROID)
  // Added 10/2022
  registry->RegisterBooleanPref(kDefaultBrowserPromptEnabled, true);

  // Added 10/2025
  dark_mode::RegisterCruxDarkModeLocalStatePrefs(registry);
#endif

  misc_metrics::UptimeMonitorImpl::RegisterPrefsForMigration(registry);
  misc_metrics::FingerprintFrequencyMetrics::RegisterPrefsForMigration(
      registry);
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  crux_wallet::RegisterLocalStatePrefsForMigration(registry);
#endif
  crux_search::BackupResultsMetrics::RegisterLocalStatePrefsForMigration(
      registry);
  crux_search_conversion::p3a::RegisterLocalStatePrefsForMigration(registry);
  crux_shields::RegisterPrefsForAdBlockServiceForMigration(registry);
#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
  crux_stats::RegisterLocalStatePrefsForMigration(registry);
#endif
  p3a::MetricLogStore::RegisterLocalStatePrefsForMigration(registry);
  p3a::RotationScheduler::RegisterLocalStatePrefsForMigration(registry);

#if BUILDFLAG(ENABLE_CRUX_ADS)
  crux_ads::RegisterLocalStatePrefsForMigration(registry);
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
  crux_vpn::RegisterLocalStatePrefsForMigration(registry);
#endif

  ntp_background_images::NTPBackgroundImagesService::
      RegisterLocalStatePrefsForMigration(registry);
}

void RegisterLocalStatePrefs(PrefRegistrySimple* registry) {
  crux_shields::RegisterPrefsForAdBlockService(registry);
  // `kStatsReportingEnabled` is the user/policy-facing opt-in for anonymous
  // usage pings. It is read by other systems (privacy settings UI, policy
  // map, referrals service, SERP tab helper, Crux Origin service) that
  // remain compiled in even when the stats updater itself is excluded, so
  // it must always be registered.
  registry->RegisterBooleanPref(kStatsReportingEnabled, true);
#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
  crux_stats::RegisterLocalStatePrefs(registry);
#endif
  crux_origin::RegisterLocalStatePrefs(registry);
#if BUILDFLAG(ENABLE_LOCAL_AI)
  local_ai::prefs::RegisterLocalStatePrefs(registry);
#endif
  ntp_background_images::RegisterLocalStatePrefs(registry);
  RegisterPrefsForCruxReferralsService(registry);
  crux_l10n::RegisterLocalStatePrefsForMigration(registry);
#if BUILDFLAG(IS_MAC)
  // Turn off super annoying 'Hold to quit'
  registry->SetDefaultPrefValue(prefs::kConfirmToQuitEnabled,
                                base::Value(false));
#endif
#if BUILDFLAG(ENABLE_TOR)
  tor::TorProfileService::RegisterLocalStatePrefs(registry);
#endif
  registry->SetDefaultPrefValue(
      metrics::prefs::kMetricsReportingEnabled,
      base::Value(GetDefaultPrefValueForMetricsReporting()));

  p3a::P3AService::RegisterPrefs(registry,
#if !BUILDFLAG(IS_ANDROID)
                                 first_run::IsChromeFirstRun());
#else
                                 // CruxP3AService::RegisterPrefs
                                 // doesn't use this arg on Android
                                 false);
#endif  // !BUILDFLAG(IS_ANDROID)

  crux_shields::RegisterShieldsP3ALocalPrefs(registry);
#if !BUILDFLAG(IS_ANDROID)
  CruxNewTabMessageHandler::RegisterLocalStatePrefs(registry);
  CruxWindowTracker::RegisterPrefs(registry);
  whats_new::RegisterLocalStatePrefs(registry);

  registry->RegisterBooleanPref(kEnableSearchSuggestionsByDefault, false);
#endif

#if defined(TOOLKIT_VIEWS)
  onboarding::RegisterLocalStatePrefs(registry);
  registry->RegisterBooleanPref(sidebar::kTargetUserForSidebarEnabledTest,
                                false);
  crux_tabs::RegisterLocalStatePrefs(registry);
#endif

#if BUILDFLAG(ENABLE_CRASH_DIALOG)
  registry->RegisterBooleanPref(kDontAskForCrashReporting, false);
#endif

#if BUILDFLAG(ENABLE_WIDEVINE)
  RegisterWidevineLocalstatePrefs(registry);
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  decentralized_dns::RegisterLocalStatePrefs(registry);
#endif

  RegisterLocalStatePrefsForMigration(registry);

  crux_search_conversion::p3a::RegisterLocalStatePrefs(registry);
  SearchEngineTrackerFactory::RegisterLocalStatePrefs(registry);
  registry->RegisterBooleanPref(
      crux_search::prefs::kNewTabV1SourceEnabledAtFirstRun, false);
  registry->RegisterStringPref(crux_search::prefs::kNewTabV1SourceSuffix, "");

#if BUILDFLAG(ENABLE_CRUX_VPN)
  crux_vpn::RegisterLocalStatePrefs(registry);
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
  ai_chat::prefs::RegisterLocalStatePrefs(registry);
#endif

  skus::RegisterLocalStatePrefs(registry);

#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_ANDROID)
  DayZeroBrowserUIExptManager::RegisterLocalStatePrefs(registry);
#endif

  registry->RegisterStringPref(::prefs::kCruxVpnDnsConfig, std::string());

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  crux_wallet::RegisterLocalStatePrefs(registry);
#endif

  misc_metrics::ProcessMiscMetrics::RegisterPrefs(registry);
  misc_metrics::PageMetrics::RegisterPrefs(registry);
  misc_metrics::FingerprintFrequencyMetrics::RegisterPrefs(registry);
#if BUILDFLAG(ENABLE_AI_CHAT)
  ai_chat::AIChatMetrics::RegisterPrefs(registry);
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
  crux_ads::CruxStatsHelper::RegisterLocalStatePrefs(registry);
  crux_ads::RegisterLocalStatePrefs(registry);
#endif

  misc_metrics::GeneralBrowserUsage::RegisterPrefs(registry);
#if BUILDFLAG(IS_ANDROID)
  misc_metrics::QuickSearchMetrics::RegisterPrefs(registry);
#endif
  crux_search::BackupResultsServiceImpl::RegisterLocalStatePrefs(registry);

#if BUILDFLAG(ENABLE_PLAYLIST)
  playlist::PlaylistServiceFactory::RegisterLocalStatePrefs(registry);
#endif
#if BUILDFLAG(ENABLE_WEB_DISCOVERY_NATIVE)
  web_discovery::WebDiscoveryService::RegisterLocalStatePrefs(registry);
#endif
#if BUILDFLAG(ENABLE_SPEEDREADER)
  speedreader::SpeedreaderService::RegisterLocalStatePrefs(registry);
#endif

  // Enable seeing internal pages by default (without going to chrome-urls page
  // and clicking "Enable internal debugging pages" button).
  registry->SetDefaultPrefValue(chrome_urls::kInternalOnlyUisEnabled,
                                base::Value(true));

#if BUILDFLAG(IS_WIN)
  windows_recall::RegisterLocalStatePrefs(registry);
#endif

#if BUILDFLAG(ENABLE_OMAHA4)
  crux_updater::RegisterLocalStatePrefs(registry);
#endif

#if !BUILDFLAG(IS_IOS)
  registry->RegisterBooleanPref(
      crux_shields::prefs::kAllowElementBlockerInPrivateMode, false);
#endif
}

}  // namespace crux
