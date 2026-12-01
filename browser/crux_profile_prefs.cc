/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_profile_prefs.h"

#include <string>

#include "base/feature_list.h"
#include "crux/browser/crux_browser_features.h"
#include "crux/browser/crux_shields/crux_shields_web_contents_observer.h"
#include "crux/browser/new_tab/new_tab_shows_options.h"
#include "crux/browser/search_engines/search_engine_tracker.h"
#include "crux/browser/translate/crux_translate_prefs_migration.h"
#include "crux/browser/ui/bookmark/crux_bookmark_prefs.h"
#include "crux/browser/ui/crux_mouse/crux_mouse_prefs.h"
#include "crux/browser/ui/focus_mode/focus_mode_prefs.h"
#include "crux/browser/ui/omnibox/crux_omnibox_client_impl.h"
#include "crux/common/pref_names.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_account/prefs.h"
#include "crux/components/crux_adaptive_captcha/crux_adaptive_captcha_service.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "crux/components/crux_origin/pref_names.h"
#include "crux/components/crux_perf_predictor/browser/p3a_bandwidth_savings_tracker.h"
#include "crux/components/crux_perf_predictor/browser/perf_predictor_tab_helper.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/crux_rewards/core/pref_registry.h"
#include "crux/components/crux_search/browser/crux_search_default_host.h"
#include "crux/components/crux_search/common/crux_search_utils.h"
#include "crux/components/crux_search_conversion/utils.h"
#include "crux/components/crux_shields/content/browser/ad_block_pref_service.h"
#include "crux/components/crux_shields/core/browser/crux_shields_p3a.h"
#include "crux/components/crux_shields/core/browser/crux_shields_settings_service.h"
#include "crux/components/crux_shields/core/common/pref_names.h"
#include "crux/components/crux_sync/crux_sync_prefs.h"
#include "crux/components/crux_talk/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/crux_wayback_machine/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/de_amp/common/pref_names.h"
#include "crux/components/debounce/core/browser/debounce_service.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/global_privacy_control/pref_names.h"
#include "crux/components/ipfs/ipfs_prefs.h"
#include "crux/components/local_ai/buildflags/buildflags.h"
#include "crux/components/ntp_background_images/browser/view_counter_service.h"
#include "crux/components/ntp_background_images/buildflags/buildflags.h"
#include "crux/components/ntp_background_images/common/view_counter_pref_registry.h"
#include "crux/components/omnibox/browser/crux_omnibox_prefs.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/query_filter/common/pref_names.h"
#include "crux/components/request_otr/common/buildflags/buildflags.h"
#include "crux/components/search_engines/crux_prepopulated_engines.h"
#include "crux/components/serp_metrics/pref_names.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "crux/components/webcompat_reporter/common/pref_names.h"
#include "build/build_config.h"
#include "chrome/browser/new_tab_page/prefs/ntp_pref_names.h"
#include "chrome/browser/prefetch/pref_names.h"
#include "chrome/browser/prefs/session_startup_pref.h"
#include "chrome/browser/preloading/preloading_prefs.h"
#include "chrome/common/pref_names.h"
#include "components/bookmarks/common/bookmark_pref_names.h"
#include "components/content_settings/core/common/pref_names.h"
#include "components/embedder_support/pref_names.h"
#include "components/gcm_driver/gcm_buildflags.h"
#include "components/history/core/common/pref_names.h"
#include "components/omnibox/browser/omnibox_prefs.h"
#include "components/password_manager/core/common/password_manager_pref_names.h"
#include "components/policy/core/common/policy_pref_names.h"
#include "components/pref_registry/pref_registry_syncable.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/privacy_sandbox/privacy_sandbox_prefs.h"
#include "components/safe_browsing/core/common/safe_browsing_prefs.h"
#include "components/search_engines/search_engines_pref_names.h"
#include "components/signin/public/base/signin_pref_names.h"
#include "components/spellcheck/browser/pref_names.h"
#include "components/sync/base/pref_names.h"
#include "extensions/buildflags/buildflags.h"
#include "third_party/widevine/cdm/buildflags.h"

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/browser/crux_news_controller.h"
#include "crux/components/crux_news/browser/crux_news_p3a.h"
#include "crux/components/crux_news/browser/crux_news_pref_manager.h"
#include "crux/components/crux_news/common/p3a_pref_names.h"
#include "crux/components/crux_news/common/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)

#if BUILDFLAG(ENABLE_CRUX_TALK)
#include "crux/components/crux_talk/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/browser/model_service.h"
#include "crux/components/ai_chat/core/common/features.h"
#include "crux/components/ai_chat/core/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/components/email_aliases/email_aliases_service.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/components/crux_ads/core/public/prefs/obsolete_pref_util.h"
#include "crux/components/crux_ads/core/public/prefs/pref_registry.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
#include "crux/components/crux_wayback_machine/pref_names.h"
#endif

#if !BUILDFLAG(USE_GCM_FROM_PLATFORM)
#include "crux/browser/gcm_driver/crux_gcm_utils.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/speedreader_pref_migration.h"
#include "crux/components/speedreader/speedreader_service.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/components/tor/tor_profile_service.h"
#endif

#if BUILDFLAG(IS_ANDROID)
#include "components/feed/core/common/pref_names.h"
#include "components/feed/core/shared_prefs/pref_names.h"
#include "components/translate/core/browser/translate_pref_names.h"
#endif

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/themes/pref_names.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/browser/ui/webui/crux_welcome_page/crux_welcome_page_prefs.h"
#include "crux/components/crux_private_new_tab_ui/common/pref_names.h"
#include "chrome/browser/ui/webui/bookmarks/bookmark_prefs.h"
#include "chrome/browser/ui/webui/side_panel/bookmarks/bookmarks.mojom.h"
#endif

#if BUILDFLAG(ENABLE_WEB_DISCOVERY_NATIVE)
#include "crux/components/web_discovery/browser/web_discovery_service.h"
#endif

#if BUILDFLAG(ENABLE_REQUEST_OTR)
#include "crux/components/request_otr/browser/request_otr_service.h"
#endif

#if defined(TOOLKIT_VIEWS)
#include "crux/browser/ui/darker_theme/features.h"
#include "crux/browser/ui/darker_theme/pref_names.h"
#include "crux/components/sidebar/browser/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS)
#include "extensions/common/feature_switch.h"
using extensions::FeatureSwitch;
#endif

#if BUILDFLAG(ENABLE_CUSTOM_BACKGROUND)
#include "crux/browser/ntp_background/ntp_background_prefs.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/components/psst/core/browser/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/browser/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_LOCAL_AI)
#include "crux/components/local_ai/core/pref_names.h"
#endif

namespace crux {

namespace {

void OverrideDefaultPrefValues(user_prefs::PrefRegistrySyncable* registry) {
#if BUILDFLAG(IS_ANDROID)
  // Disable NTP suggestions.
  // On Android we want to have the enable_feed_v2 parameter enabled so the
  // upstream feed prefs are registered (Crux News uses its own
  // `crux_news::FetchRssLinks` for RSS discovery), but kEnableSnippets and
  // kArticlesListVisible must default to false to avoid a failed assertion
  // in CruxNewTabPage.initializeMainView. So override
  // feed::prefs::RegisterFeedSharedProfilePrefs for Android only. Related
  // Chromium commit: d3500b942cde04737bc13021173b6ffa11aaf1b9.
  registry->SetDefaultPrefValue(feed::prefs::kEnableSnippets,
                                base::Value(false));
  registry->SetDefaultPrefValue(feed::prefs::kArticlesListVisible,
                                base::Value(false));
  registry->SetDefaultPrefValue(feed::prefs::kEnableSnippetsByDse,
                                base::Value(false));
#else
  // Turn on most visited mode on NTP by default.
  // We can turn customization mode on when we have add-shortcut feature.
  registry->SetDefaultPrefValue(ntp_prefs::kNtpCustomLinksVisible,
                                base::Value(false));

  registry->SetDefaultPrefValue(
      bookmarks_webui::prefs::kBookmarksViewType,
      base::Value(static_cast<int>(side_panel::mojom::ViewType::kCompact)));
#endif  // BUILDFLAG(IS_ANDROID)

  // Restore last profile on restart
  registry->SetDefaultPrefValue(
      prefs::kRestoreOnStartup,
      base::Value(SessionStartupPref::kPrefValueLast));

  // Show download prompt by default
  registry->SetDefaultPrefValue(prefs::kPromptForDownload, base::Value(true));

  // Not using chrome's web service for resolving navigation errors
  registry->SetDefaultPrefValue(embedder_support::kAlternateErrorPagesEnabled,
                                base::Value(false));

  // Disable safebrowsing reporting
  registry->SetDefaultPrefValue(
      prefs::kSafeBrowsingExtendedReportingOptInAllowed, base::Value(false));

  // Explicitly disable safe browsing extended reporting by default in case they
  // change it in upstream.
  registry->SetDefaultPrefValue(prefs::kSafeBrowsingScoutReportingEnabled,
                                base::Value(false));

  // Disable safe browsing deep scanning per security/privacy team.
  registry->SetDefaultPrefValue(prefs::kSafeBrowsingDeepScanningEnabled,
                                base::Value(false));

#if defined(TOOLKIT_VIEWS)
  // Disable side search by default.
  // Copied from side_search_prefs.cc because it's not exported.
  constexpr char kSideSearchEnabled[] = "side_search.enabled";
  registry->SetDefaultPrefValue(kSideSearchEnabled, base::Value(false));
#endif

  // Disable search suggestion
  registry->SetDefaultPrefValue(prefs::kSearchSuggestEnabled,
                                base::Value(false));

  // Disable "Use a prediction service to load pages more quickly"
  registry->SetDefaultPrefValue(
      prefetch::prefs::kNetworkPredictionOptions,
      base::Value(
          static_cast<int>(prefetch::NetworkPredictionOptions::kDisabled)));

  // Disable default webstore icons in topsites or apps.
  registry->SetDefaultPrefValue(policy::policy_prefs::kHideWebStoreIcon,
                                base::Value(true));

  // Do not mark Password Manager app menu item as new
  registry->SetDefaultPrefValue(
      password_manager::prefs::kPasswordsPrefWithNewLabelUsed,
      base::Value(true));

  // Password leak detection should be disabled
  registry->SetDefaultPrefValue(
      password_manager::prefs::kPasswordLeakDetectionEnabled,
      base::Value(false));
  registry->SetDefaultPrefValue(syncer::prefs::internal::kSyncPayments,
                                base::Value(false));

  // Enabled by default after fixing
  // https://github.com/brave/brave-browser/issues/18017
  registry->SetDefaultPrefValue(prefs::kEnableMediaRouter, base::Value(true));

  // Disable @aimode search keyword
  // Currently, upstream only defines an int kAIModeAllowed = 0 value and check
  // against it (see components/omnibox/browser/omnibox_prefs.cc).
  registry->SetDefaultPrefValue(omnibox::kAIModeSettings, base::Value(-1));

  // Disables WebRTC logs collection.
  registry->SetDefaultPrefValue(prefs::kWebRtcEventLogCollectionAllowed,
                                base::Value(false));
  registry->SetDefaultPrefValue(prefs::kWebRtcTextLogCollectionAllowed,
                                base::Value(false));
}

}  // namespace

void RegisterProfilePrefsForMigration(
    user_prefs::PrefRegistrySyncable* registry) {
#if !BUILDFLAG(IS_ANDROID)
  // Added 10/2022
  registry->RegisterIntegerPref(kDefaultBrowserLaunchingCount, 0);

  // Added 10/2025
  registry->RegisterBooleanPref(dark_mode::kCruxDarkModeMigrated, false);
#endif
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  crux_wallet::RegisterProfilePrefsForMigration(registry);
#endif

  // Restore "Other Bookmarks" migration
  registry->RegisterBooleanPref(kOtherBookmarksMigrated, false);

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  // Added 05/2021
  registry->RegisterBooleanPref(crux_news::prefs::kCruxNewsIntroDismissed,
                                false);
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS)
  registry->RegisterIntegerPref(kCruxSearchVisitCount, 0);
#endif

  // Added 24/11/2022: https://github.com/brave/brave-core/pull/16027
#if !BUILDFLAG(IS_IOS) && !BUILDFLAG(IS_ANDROID)
  registry->RegisterStringPref(kFTXAccessToken, "");
  registry->RegisterStringPref(kFTXOauthHost, "");
  registry->RegisterBooleanPref(kFTXNewTabPageShowFTX, false);
  registry->RegisterBooleanPref(kCryptoDotComNewTabPageShowCryptoDotCom, false);
  registry->RegisterBooleanPref(kCryptoDotComHasBoughtCrypto, false);
  registry->RegisterBooleanPref(kCryptoDotComHasInteracted, false);
  registry->RegisterStringPref(kGeminiAccessToken, "");
  registry->RegisterStringPref(kGeminiRefreshToken, "");
  registry->RegisterBooleanPref(kNewTabPageShowGemini, false);
#endif

  // Added 24/11/2022: https://github.com/brave/brave-core/pull/16027
#if !BUILDFLAG(IS_IOS)
  registry->RegisterStringPref(kBinanceAccessToken, "");
  registry->RegisterStringPref(kBinanceRefreshToken, "");
  registry->RegisterBooleanPref(kNewTabPageShowBinance, false);
  registry->RegisterBooleanPref(kCruxSuggestedSiteSuggestionsEnabled, false);
#endif

  // Added Feb 2023
  registry->RegisterBooleanPref(crux_rewards::prefs::kShowButton, true);

  crux_rewards::RegisterProfilePrefsForMigration(registry);

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  crux_news::p3a::prefs::RegisterProfileNewsMetricsPrefsForMigration(registry);
#endif

  // Added May 2023
#if defined(TOOLKIT_VIEWS)
  registry->RegisterBooleanPref(sidebar::kSidebarAlignmentChangedTemporarily,
                                false);

  // Added 2026-06
  // Upstream handles panel width from sidebar v2.
  registry->RegisterIntegerPref(sidebar::kSidePanelWidth, 0);
#endif

  // Added 2023-09
  ntp_background_images::RegisterProfilePrefsForMigration(registry);

  // Added 2023-11
  crux_sync::Prefs::RegisterProfilePrefsForMigration(registry);

#if BUILDFLAG(ENABLE_CRUX_ADS)
  // Added 2023-11
  crux_ads::RegisterProfilePrefsForMigration(registry);
#endif

  // Added 2024-04
#if BUILDFLAG(ENABLE_AI_CHAT)
  ai_chat::prefs::RegisterProfilePrefsForMigration(registry);
#endif

  crux_shields::RegisterShieldsP3AProfilePrefsForMigration(registry);
  crux_shields::AdBlockPrefService::RegisterProfilePrefsForMigration(registry);

  // Added 2024-05
  ipfs::RegisterDeprecatedIpfsPrefs(registry);

  // Added 2024-07
  registry->RegisterBooleanPref(kHangoutsEnabled, false);

  // Added 2025-05
#if !BUILDFLAG(IS_IOS) && !BUILDFLAG(IS_ANDROID)
  registry->RegisterBooleanPref(kWebTorrentEnabled, false);
#endif

  // Added 2025-08 - Speedreader preference migration
#if BUILDFLAG(ENABLE_SPEEDREADER)
  speedreader::RegisterProfilePrefsForMigration(registry);
#endif

  // Added 2025-09
  SearchEngineTrackerFactory::RegisterProfilePrefsForMigration(registry);

  // Added 2025-10
  registry->RegisterBooleanPref(kNoScriptControlType, false);

  // Added 2025-12
  registry->RegisterBooleanPref(prefs::kAddOpenSearchEngines, false);

  // Added 2026-03
  registry->RegisterDictionaryPref(
      serp_metrics::prefs::kDeprecatedSerpMetricsTimePeriodStorage);

  // Added 2026-03
  registry->RegisterBooleanPref(kNewTabPageHideAllWidgets, false);

  // Added 2026-06
  registry->RegisterBooleanPref(kTabsSearchShow, false);

  // Added 2026-07
#if !BUILDFLAG(IS_ANDROID)
  registry->RegisterBooleanPref(::bookmarks::prefs::kAlwaysShowBookmarkBarOnNTP,
                                false);
#endif

  // Added 10/2026.
  registry->RegisterBooleanPref(kMRUCyclingEnabled, false);

#if BUILDFLAG(ENABLE_TOR)
  tor::TorProfileService::RegisterProfilePrefsForMigration(registry);
#endif
}

void RegisterProfilePrefs(user_prefs::PrefRegistrySyncable* registry) {
  crux_shields::CruxShieldsWebContentsObserver::RegisterProfilePrefs(
      registry);

  crux_perf_predictor::PerfPredictorTabHelper::RegisterProfilePrefs(registry);
  crux_perf_predictor::P3ABandwidthSavingsTracker::RegisterProfilePrefs(
      registry);
  // autofill
  registry->RegisterBooleanPref(kCruxAutofillPrivateWindows, true);
  registry->RegisterBooleanPref(kCruxPasswordManagerFillEnabled, true);
  // appearance
  registry->RegisterBooleanPref(kShowBookmarksButton, false);

  registry->RegisterBooleanPref(kShowSidePanelButton, false);
  registry->RegisterBooleanPref(kShowScreenshotButton, false);
  registry->RegisterBooleanPref(kLocationBarIsWide, true);
  registry->RegisterBooleanPref(kTabMuteIndicatorNotClickable, false);

  crux_sync::Prefs::RegisterProfilePrefs(registry);

  crux_shields::RegisterShieldsP3AProfilePrefs(registry);

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  crux_news::prefs::RegisterProfilePrefs(registry);
#endif

  // TODO(shong): Migrate this to local state also and guard in ENABLE_WIDEVINE.
  // We don't need to display "don't ask widevine prompt option" in settings
  // if widevine is disabled.
  // F/u issue: https://github.com/brave/brave-browser/issues/7000
  registry->RegisterBooleanPref(kAskEnableWidvine, true);

  // Default Crux shields
  registry->RegisterBooleanPref(kAdControlType, true);
  registry->RegisterBooleanPref(kShieldsAdvancedViewEnabled, false);

#if !BUILDFLAG(USE_GCM_FROM_PLATFORM)
  // PushMessaging
  gcm::RegisterGCMProfilePrefs(registry);
#endif

  registry->RegisterBooleanPref(kShieldsStatsBadgeVisible, true);
  registry->RegisterBooleanPref(kGoogleLoginControlType, true);
  registry->RegisterIntegerPref(prefs::kCruxHistoryRetentionDays, 90);
  registry->RegisterBooleanPref(
      query_filter::kTrackingQueryParametersFilteringEnabled, true);
  registry->RegisterBooleanPref(
      global_privacy_control::kGlobalPrivacyControlEnabled, true);
  registry->RegisterBooleanPref(crux_shields::prefs::kAdBlockDeveloperMode,
                                false);
  registry->RegisterIntegerPref(crux_shields::prefs::kShieldsDisabledCount, 0);
  registry->RegisterBooleanPref(
      crux_shields::prefs::kAdBlockOnlyModePromptDismissed, false);

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
  registry->RegisterBooleanPref(kCruxWaybackMachineEnabled, true);
  registry->RegisterBooleanPref(kCruxWaybackMachineAutoCheckEnabled, false);
#endif

  crux_adaptive_captcha::CruxAdaptiveCaptchaService::RegisterProfilePrefs(
      registry);

#if BUILDFLAG(IS_ANDROID)
  registry->RegisterBooleanPref(kDesktopModeEnabled, false);
  registry->RegisterBooleanPref(kPlayYTVideoInBrowserEnabled, true);
  registry->RegisterBooleanPref(kBackgroundVideoPlaybackEnabled, true);
  registry->RegisterBooleanPref(kSafetynetCheckFailed, false);
  registry->RegisterStringPref(kSafetynetStatus, "");
#endif

  // Importer: selected data types
  registry->RegisterBooleanPref(kImportDialogExtensions, true);
  registry->RegisterBooleanPref(kImportDialogPayments, true);

  // New Tab Page
  registry->RegisterBooleanPref(kNewTabPageShowClock, true);
  registry->RegisterStringPref(kNewTabPageClockFormat, "");
  registry->RegisterBooleanPref(kNewTabPageShowStats, false);
  registry->RegisterBooleanPref(kNewTabPageShowRewards, false);

#if BUILDFLAG(ENABLE_CRUX_TALK)
  registry->RegisterBooleanPref(crux_talk::prefs::kNewTabPageShowCruxTalk,
                                true);
  registry->RegisterBooleanPref(crux_talk::prefs::kDisabledByPolicy, false);
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
  registry->RegisterBooleanPref(kNewTabPageShowCruxVPN, true);
#endif

// Private New Tab Page
#if !BUILDFLAG(IS_ANDROID)
  crux_private_new_tab::prefs::RegisterProfilePrefs(registry);
#endif

  registry->RegisterIntegerPref(
      kNewTabPageShowsOptions,
      static_cast<int>(NewTabPageShowsOptions::kDashboard));

#if BUILDFLAG(ENABLE_CUSTOM_BACKGROUND)
  NTPBackgroundPrefs::RegisterPref(registry);
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  // Crux Wallet
  crux_wallet::RegisterProfilePrefs(registry);
#endif

#if BUILDFLAG(ENABLE_PSST)
  psst::RegisterProfilePrefs(registry);
#endif

  // Crux Search
  if (crux_search::IsDefaultAPIEnabled()) {
    crux_search::CruxSearchDefaultHost::RegisterProfilePrefs(registry);
  }

  omnibox::RegisterCruxProfilePrefs(registry);

  // Default search engine version
  registry->RegisterIntegerPref(
      prefs::kCruxDefaultSearchVersion,
      TemplateURLPrepopulateData::kCruxCurrentDataVersion);

#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
  registry->RegisterBooleanPref(kWebDiscoveryEnabled, false);
  registry->RegisterDictionaryPref(kWebDiscoveryCTAState);
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
  speedreader::SpeedreaderService::RegisterProfilePrefs(registry);
#endif

  de_amp::RegisterProfilePrefs(registry);
  debounce::DebounceService::RegisterProfilePrefs(registry);

#if BUILDFLAG(ENABLE_TOR)
  tor::TorProfileService::RegisterProfilePrefs(registry);
#endif

#if !BUILDFLAG(IS_ANDROID)
  CruxOmniboxClientImpl::RegisterProfilePrefs(registry);

  registry->RegisterBooleanPref(kEnableWindowClosingConfirm, true);
  registry->RegisterBooleanPref(crux_tabs::kEnableClosingLastTab, true);
  registry->RegisterBooleanPref(kShowFullscreenReminder, true);
  registry->RegisterBooleanPref(
      kWebViewRoundedCorners,
      base::FeatureList::IsEnabled(features::kCruxRoundedCornersByDefault));
  registry->RegisterBooleanPref(kCruxSubtleAppMenuLogo, false);

  crux_tabs::RegisterCruxProfilePrefs(registry);
  focus_mode::RegisterProfilePrefs(registry);
  crux_mouse::RegisterProfilePrefs(registry);

  crux_welcome_page::prefs::RegisterProfilePrefs(registry);
#endif  // !BUILDFLAG(IS_ANDROID)

#if BUILDFLAG(ENABLE_AI_CHAT)
  ai_chat::prefs::RegisterProfilePrefs(registry);
  ai_chat::ModelService::RegisterProfilePrefs(registry);
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  // Registered unconditionally so the prefs exist even when the kEmailAliases
  // feature is disabled at runtime. The Crux Origin settings page gates the
  // Email Aliases toggle on the build flag alone and writes
  // kEmailAliasesEnabled, which would otherwise hit an unregistered-pref
  // NOTREACHED.
  email_aliases::EmailAliasesService::RegisterProfilePrefs(registry);
#endif

#if BUILDFLAG(ENABLE_LOCAL_AI)
  local_ai::prefs::RegisterProfilePrefs(registry);
#endif

  crux_account::prefs::RegisterPrefs(registry);
  crux_origin::prefs::RegisterProfilePrefs(registry);

  crux_search_conversion::RegisterPrefs(registry);

  // kEnableMediaRouterOnRestart is used to remember the user's choice.
  registry->RegisterBooleanPref(kEnableMediaRouterOnRestart, true);

  crux_shields::CruxShieldsSettingsService::RegisterProfilePrefs(registry);

  RegisterProfilePrefsForMigration(registry);

  translate::RegisterCruxProfilePrefsForMigration(registry);

#if BUILDFLAG(ENABLE_REQUEST_OTR)
  request_otr::RequestOTRService::RegisterProfilePrefs(registry);
#endif

#if defined(TOOLKIT_VIEWS)
  bookmarks::prefs::RegisterProfilePrefs(registry);
  if (base::FeatureList::IsEnabled(darker_theme::features::kCruxDarkerTheme)) {
    registry->RegisterBooleanPref(darker_theme::prefs::kCruxDarkerMode, true);
  }
#endif  // defined(TOOLKIT_VIEWS)

#if BUILDFLAG(ENABLE_CRUX_ADS)
  crux_ads::RegisterProfilePrefs(registry);
#endif
  crux_rewards::RegisterProfilePrefs(registry);

  webcompat_reporter::prefs::RegisterProfilePrefs(registry);

#if BUILDFLAG(ENABLE_WEB_DISCOVERY_NATIVE)
  web_discovery::WebDiscoveryService::RegisterProfilePrefs(registry);
#endif

#if defined(TOOLKIT_VIEWS)
  registry->RegisterBooleanPref(prefs::kPinShareMenuButton, false);
  registry->RegisterBooleanPref(prefs::kPinPwaInstallButton, true);
#endif  // defined(TOOLKIT_VIEWS)

  registry->RegisterBooleanPref(
      crux_shields::prefs::kShredBrowsingHistoryEnabled, false);

  OverrideDefaultPrefValues(registry);
}

}  // namespace crux
