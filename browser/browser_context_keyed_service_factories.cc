/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/browser_context_keyed_service_factories.h"

#include "base/feature_list.h"
#include "crux/browser/crux_account/crux_account_service_factory.h"
#include "crux/browser/crux_adaptive_captcha/crux_adaptive_captcha_service_factory.h"
#include "crux/browser/crux_origin/crux_origin_service_factory.h"
#include "crux/browser/crux_search/backup_results_service_factory.h"
#include "crux/browser/crux_shields/ad_block_pref_service_factory.h"
#include "crux/browser/crux_shields/crux_shields_settings_service_factory.h"
#include "crux/browser/debounce/debounce_service_factory.h"
#include "crux/browser/ephemeral_storage/ephemeral_storage_service_factory.h"
#include "crux/browser/misc_metrics/profile_misc_metrics_service_factory.h"
#include "crux/browser/ntp_background/view_counter_service_factory.h"
#include "crux/browser/permissions/permission_lifetime_manager_factory.h"
#include "crux/browser/profiles/crux_renderer_updater_factory.h"
#include "crux/browser/search_engines/search_engine_provider_service_factory.h"
#include "crux/browser/search_engines/search_engine_tracker.h"
#include "crux/browser/serp_metrics/serp_metrics_service_factory.h"
#include "crux/browser/skus/skus_service_factory.h"
#include "crux/browser/sync/crux_sync_alerts_service_factory.h"
#include "crux/browser/url_sanitizer/url_sanitizer_service_factory.h"
#include "crux/browser/webcompat_reporter/webcompat_reporter_service_factory.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_account/features.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_perf_predictor/browser/named_third_party_registry_factory.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/commander/common/buildflags/buildflags.h"
#include "crux/components/containers/buildflags/buildflags.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/local_ai/buildflags/buildflags.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/request_otr/common/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/traffic_control/buildflags/buildflags.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/browser/ai_chat/ai_chat_service_factory.h"
#include "crux/browser/ai_chat/model_service_factory.h"
#include "crux/browser/ai_chat/ollama/ollama_service_factory.h"
#include "crux/browser/ai_chat/tab_tracker_service_factory.h"
#include "crux/components/ai_chat/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/crux_ads/ads_service_factory.h"
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#endif

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/commands/accelerator_service_factory.h"
#include "crux/browser/ui/tabs/shared_pinned_tab_service_factory.h"
#include "crux/browser/workspaces/workspace_service_factory.h"
#include "crux/components/commands/common/features.h"
#include "chrome/browser/ui/tabs/features.h"
#else
#include "crux/browser/crux_shields/filter_list_service_factory.h"
#include "crux/browser/ntp_background/android/ntp_background_images_bridge.h"
#endif

#if BUILDFLAG(ENABLE_LOCAL_AI)
#include "crux/browser/history_embeddings/history_embeddings_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/tor/tor_profile_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_COMMANDER)
#include "crux/browser/ui/commander/commander_service_factory.h"
#include "crux/components/commander/common/features.h"
#endif

#if defined(TOOLKIT_VIEWS)
#include "crux/browser/ui/sidebar/sidebar_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/browser/speedreader/speedreader_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_REQUEST_OTR)
#include "crux/browser/request_otr/request_otr_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_WEB_DISCOVERY_NATIVE)
#include "crux/browser/web_discovery/web_discovery_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS)
#include "crux/browser/extensions/extension_malware_blocklist_enforcer_factory.h"
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS_CORE)
#include "crux/browser/extensions/manifest_v2/crux_extensions_manifest_v2_migrator.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/browser/crux_news/crux_news_controller_factory.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/browser/psst/psst_log_service_factory.h"
#include "crux/browser/psst/psst_reporter_service_factory.h"
#include "crux/browser/psst/psst_settings_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
#include "crux/browser/containers/containers_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
#include "crux/browser/traffic_control/traffic_control_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/browser/email_aliases/email_aliases_service_factory.h"
#include "crux/components/email_aliases/features.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
#include "crux/browser/playlist/playlist_service_factory.h"
#endif

namespace crux {

void EnsureBrowserContextKeyedServiceFactoriesBuilt() {
  crux_adaptive_captcha::CruxAdaptiveCaptchaServiceFactory::GetInstance();
#if BUILDFLAG(ENABLE_CRUX_ADS)
  crux_ads::AdsServiceFactory::GetInstance();
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
  crux_origin::CruxOriginServiceFactory::GetInstance();
  crux_perf_predictor::NamedThirdPartyRegistryFactory::GetInstance();
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  crux_rewards::RewardsServiceFactory::GetInstance();
#endif
  crux_shields::AdBlockPrefServiceFactory::GetInstance();
  debounce::DebounceServiceFactory::GetInstance();
  crux::URLSanitizerServiceFactory::GetInstance();
  CruxRendererUpdaterFactory::GetInstance();
  SearchEngineProviderServiceFactory::GetInstance();
  misc_metrics::ProfileMiscMetricsServiceFactory::GetInstance();
#if BUILDFLAG(ENABLE_TOR)
  TorProfileServiceFactory::GetInstance();
#endif
  SearchEngineTrackerFactory::GetInstance();
  ntp_background_images::ViewCounterServiceFactory::GetInstance();

#if BUILDFLAG(IS_ANDROID)
  crux_shields::FilterListServiceFactory::GetInstance();
  ntp_background_images::NTPBackgroundImagesBridgeFactory::GetInstance();
#endif

  webcompat_reporter::WebcompatReporterServiceFactory::GetInstance();

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  crux_news::CruxNewsControllerFactory::GetInstance();
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  crux_wallet::CruxWalletServiceFactory::GetInstance();
#endif

#if !BUILDFLAG(IS_ANDROID)
  if (base::FeatureList::IsEnabled(commands::features::kCruxCommands)) {
    commands::AcceleratorServiceFactory::GetInstance();
  }
#endif

#if BUILDFLAG(ENABLE_COMMANDER)
  if (base::FeatureList::IsEnabled(features::kCruxCommander)) {
    commander::CommanderServiceFactory::GetInstance();
  }
#endif

  EphemeralStorageServiceFactory::GetInstance();
  PermissionLifetimeManagerFactory::GetInstance();
  skus::SkusServiceFactory::GetInstance();
#if BUILDFLAG(ENABLE_CRUX_VPN)
  crux_vpn::CruxVpnServiceFactory::GetInstance();
#endif
#if BUILDFLAG(ENABLE_PLAYLIST)
  // Always instantiate the factory so Playlist prefs are registered, even when
  // the feature flag is off. The factory itself returns null from
  // BuildServiceInstanceForBrowserContext when the feature is disabled.
  playlist::PlaylistServiceFactory::GetInstance();
#endif
#if BUILDFLAG(ENABLE_REQUEST_OTR)
  request_otr::RequestOTRServiceFactory::GetInstance();
#endif

  CruxSyncAlertsServiceFactory::GetInstance();

#if BUILDFLAG(ENABLE_CONTAINERS)
  ContainersServiceFactory::GetInstance();
#endif

#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
  TrafficControlServiceFactory::GetInstance();
#endif

#if !BUILDFLAG(IS_ANDROID)
  if (base::FeatureList::IsEnabled(tabs::kCruxSharedPinnedTabs)) {
    SharedPinnedTabServiceFactory::GetInstance();
  }
#endif

#if defined(TOOLKIT_VIEWS)
  sidebar::SidebarServiceFactory::GetInstance();
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
  speedreader::SpeedreaderServiceFactory::GetInstance();
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (ai_chat::features::IsAIChatEnabled()) {
    ai_chat::AIChatServiceFactory::GetInstance();
    ai_chat::ModelServiceFactory::GetInstance();
    ai_chat::OllamaServiceFactory::GetInstance();
    ai_chat::TabTrackerServiceFactory::GetInstance();
  }
#endif

  crux_search::BackupResultsServiceFactory::GetInstance();

#if BUILDFLAG(ENABLE_LOCAL_AI)
  history_embeddings::HistoryEmbeddingsServiceFactory::GetInstance();
#endif

#if BUILDFLAG(ENABLE_WEB_DISCOVERY_NATIVE)
  web_discovery::WebDiscoveryServiceFactory::GetInstance();
#endif

  if (crux_account::features::IsCruxAccountEnabled()) {
    crux_account::CruxAccountServiceFactory::GetInstance();
  }

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  if (email_aliases::features::IsEmailAliasesEnabled()) {
    email_aliases::EmailAliasesServiceFactory::GetInstance();
  }
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS)
  extensions::ExtensionMalwareBlocklistEnforcerFactory::GetInstance();
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS_CORE)
  extensions_mv2::ExtensionsManifestV2MigratorFactory::GetInstance();
#endif
  CruxShieldsSettingsServiceFactory::GetInstance();

#if BUILDFLAG(ENABLE_PSST)
  PsstSettingsServiceFactory::GetInstance();
  PsstReporterServiceFactory::GetInstance();
  PsstLogServiceFactory::GetInstance();
#endif  // BUILDFLAG(ENABLE_PSST)

  serp_metrics::SerpMetricsServiceFactory::GetInstance();

#if !BUILDFLAG(IS_ANDROID)
  WorkspaceServiceFactory::GetInstance();
#endif
}

}  // namespace crux
