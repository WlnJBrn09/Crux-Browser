// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/tabs/public/crux_tab_features.h"

#include <memory>

#include "base/check.h"
#include "base/check_deref.h"
#include "base/feature_list.h"
#include "base/functional/bind.h"
#include "crux/browser/crux_shields/crux_shields_tab_helper.h"
#include "crux/browser/crux_tab_helpers.h"
#include "crux/browser/image_metadata_stripper/file_upload_controller.h"
#include "crux/browser/misc_metrics/captcha_metrics.h"
#include "crux/browser/misc_metrics/page_metrics_tab_helper.h"
#include "crux/browser/onboarding/onboarding_tab_helper.h"
#include "crux/browser/serp_metrics/serp_metrics_tab_helper.h"
#include "crux/browser/ui/side_panel/crux_side_panel_utils.h"
#include "crux/browser/ui/sidebar/sidebar_tab_helper.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_perf_predictor/browser/perf_predictor_tab_helper.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/image_metadata_stripper/common/features.h"
#include "crux/components/local_ai/buildflags/buildflags.h"
#include "crux/components/misc_metrics/features.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/request_otr/common/buildflags/buildflags.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/page_action/action_ids.h"
#include "chrome/browser/ui/page_action/page_action_controller.h"
#include "chrome/browser/ui/side_panel/side_panel_registry.h"
#include "chrome/browser/ui/tabs/public/tab_features.h"
#include "chrome/browser/ui/thumbnails/thumbnail_tab_helper.h"
#include "chrome/common/chrome_isolated_world_ids.h"
#include "components/tabs/public/tab_interface.h"
#include "third_party/widevine/cdm/buildflags.h"

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/crux_ads/creatives/search_result_ad/creative_search_result_ad_tab_helper.h"
#include "crux/browser/crux_ads/tabs/ads_tab_helper.h"
#endif

#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
#include "crux/browser/ui/geolocation/crux_geolocation_permission_tab_helper.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_tab_helper.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/crux_wallet/crux_wallet_tab_helper.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
#include "crux/components/crux_wayback_machine/crux_wayback_machine_tab_helper.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
#include "crux/browser/playlist/playlist_service_factory.h"
#include "crux/components/playlist/content/browser/playlist_tab_helper.h"
#include "crux/components/playlist/core/browser/utils.h"
#include "components/user_prefs/user_prefs.h"
#endif  // BUILDFLAG(ENABLE_PLAYLIST)

#if BUILDFLAG(ENABLE_WIDEVINE)
#include "crux/browser/widevine/crux_drm_tab_helper.h"
#endif

#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
#include "crux/browser/web_discovery/web_discovery_tab_helper.h"
#endif

#if BUILDFLAG(ENABLE_REQUEST_OTR)
#include "crux/browser/request_otr/request_otr_tab_helper.h"
#include "crux/components/request_otr/common/features.h"
#endif

#if BUILDFLAG(IS_WIN)
#include "crux/browser/new_tab/background_color_tab_helper.h"
#include "crux/browser/ui/crux_ui_features.h"
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
#include "crux/browser/containers/container_tab_tracker.h"
#include "crux/browser/ui/views/page_action/partitioned_storage_page_action_controller.h"
#include "crux/components/containers/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_LOCAL_AI)
#include "crux/browser/history_embeddings/history_embeddings_tab_helper.h"
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/browser/ai_chat/ai_chat_tab_helper_factory.h"
#include "crux/browser/ai_chat/ai_chat_utils.h"
#include "crux/browser/ai_chat/tab_data_web_contents_observer.h"
#include "crux/browser/ai_chat/web_mcp_injection/web_mcp_injector.h"
#include "crux/components/ai_chat/content/browser/ai_chat_tab_helper.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/browser/psst/psst_log_service_factory.h"
#include "crux/browser/psst/psst_reporter_service_factory.h"
#include "crux/browser/psst/psst_settings_service_factory.h"
#include "crux/browser/psst/psst_tab_web_contents_observer.h"
#include "crux/browser/psst/psst_ui_delegate_impl.h"
#include "crux/browser/psst/psst_ui_desktop_presenter.h"
#include "crux/components/psst/core/common/features.h"
#include "chrome/browser/browser_process.h"
#include "components/variations/service/variations_service.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/browser/ui/speedreader/speedreader_tab_helper.h"
#include "crux/components/speedreader/common/features.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/ui/views/page_action/onion_location_page_action_controller.h"
#include "crux/components/tor/onion_location_tab_helper.h"
#include "crux/components/tor/tor_tab_helper.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/browser/crux_news/crux_news_tab_helper.h"
#include "crux/browser/ui/views/page_action/crux_news_page_action_controller.h"
#endif

namespace tabs {

namespace {

#if BUILDFLAG(ENABLE_PLAYLIST)
// Returns nullptr when Playlist is disallowed or unavailable for the profile.
std::unique_ptr<playlist::PlaylistTabHelper> MaybeCreatePlaylistTabHelper(
    tabs::TabInterface& tab) {
  content::BrowserContext* const context =
      tab.GetContents()->GetBrowserContext();
  if (!playlist::IsPlaylistAllowed(user_prefs::UserPrefs::Get(context))) {
    return nullptr;
  }
  auto* const playlist_service =
      playlist::PlaylistServiceFactory::GetForBrowserContext(context);
  if (!playlist_service) {
    return nullptr;
  }
  return playlist::PlaylistTabHelper::Create(tab, playlist_service);
}
#endif  // BUILDFLAG(ENABLE_PLAYLIST)

}  // namespace

// static
CruxTabFeatures* CruxTabFeatures::FromTabFeatures(TabFeatures* tab_features) {
  return static_cast<CruxTabFeatures*>(tab_features);
}

CruxTabFeatures::CruxTabFeatures() = default;
CruxTabFeatures::~CruxTabFeatures() = default;

void CruxTabFeatures::OnWillDiscardContents(
    TabInterface* tab,
    content::WebContents* old_contents,
    content::WebContents* new_contents) {
  crux::AttachTabHelpers(new_contents);
}

void CruxTabFeatures::Init(TabInterface& tab, Profile* profile) {
  TabFeatures::Init(tab, profile);
  page_actions::PageActionController& page_action_controller =
      CHECK_DEREF(page_actions::PageActionController::From(&tab));

#if BUILDFLAG(ENABLE_AI_CHAT)
  // Created first, as other features may look it up through the tab.
  ai_chat_tab_helper_ = ai_chat::MaybeCreateAIChatTabHelper(tab);
#endif

  crux::AttachTabHelpers(tab.GetContents());
  // Upstream's discard path does not run `AttachTabHelpers` on the replacement
  // contents, so Crux's helpers are re-attached to it on discard.
  will_discard_contents_subscription_ =
      tab.RegisterWillDiscardContents(base::BindRepeating(
          &CruxTabFeatures::OnWillDiscardContents, base::Unretained(this)));

  // Expect upstream's Init to create the registry.
  auto* side_panel_registry = SidePanelRegistry::From(&tab);
  CHECK(side_panel_registry);
  crux::RegisterContextualSidePanel(side_panel_registry, tab.GetContents());

  // `thumbnail_tab_helper_` is not instantiated because we disable
  // `kTabHoverCardImages`, however we do want `thumbnail_tab_helper_` to be
  // a valid instance, so we can switch hover modes via settings.
  if (!thumbnail_tab_helper_) {
    thumbnail_tab_helper_ =
        GetUserDataFactory().CreateInstance<ThumbnailTabHelper>(
            tab, tab, tab.GetContents());
  }

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (ai_chat::IsAllowedForContext(profile)) {
    tab_data_observer_ = std::make_unique<ai_chat::TabDataWebContentsObserver>(
        tab.GetHandle().raw_value(), tab);
    // Injects Crux-provided WebMCP tools into matching pages; see
    // WebMcpInjector. Null when WebMCP is disabled or has no rules.
    web_mcp_injector_ = ai_chat::WebMcpInjector::MaybeCreate(tab);
  }
#endif

#if BUILDFLAG(ENABLE_PSST)
  // The PSST page action may be absent even when it exists (e.g. in unit
  // tests that don't register the browser's action items), so guard on
  // ActionExists() to avoid operating on an unregistered page action model.
  if (!profile->IsOffTheRecord() &&
      base::FeatureList::IsEnabled(psst::features::kEnablePsst) &&
      page_action_controller.ActionExists(kActionShowPsstIcon)) {
    psst_action_controller_ =
        std::make_unique<page_actions::PsstActionController>(
            tab, page_action_controller);
    auto* psst_settings_service =
        PsstSettingsServiceFactory::GetForProfile(profile);
    auto* variations_service = g_browser_process->variations_service();
    psst_web_contents_observer_ = psst::PsstTabWebContentsObserver::MaybeCreate(
        tab, profile,
        std::make_unique<psst::PsstUiDelegateImpl>(
            psst_settings_service,
            PsstReporterServiceFactory::GetForProfile(profile),
            std::make_unique<psst::PsstUiDesktopPresenter>(
                tab, psst_action_controller_->AsWeakPtr())),
        psst_settings_service, variations_service,
        PsstLogServiceFactory::GetForBrowserContext(profile),
        ISOLATED_WORLD_ID_CRUX_PSST);
  }
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
  if (base::FeatureList::IsEnabled(containers::features::kContainers)) {
    container_tab_tracker_ = containers::ContainerTabTracker::MaybeCreate(tab);
    // The page action may be absent even when the controller exists (e.g. in
    // unit tests that don't register the browser's action items), so guard on
    // ActionExists() to avoid creating a controller that would operate on an
    // unregistered page action model.
    if (page_action_controller.ActionExists(kActionShowPartitionedStorage)) {
      partitioned_storage_page_action_controller_ = std::make_unique<
          page_actions::PartitionedStoragePageActionController>(
          tab, page_action_controller);
      partitioned_storage_page_action_controller_->Init();
    }
  }
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
  // Created before the page action controller, which observes it.
  speedreader_tab_helper_ = speedreader::SpeedreaderTabHelper::MaybeCreate(tab);
  if (base::FeatureList::IsEnabled(
          speedreader::features::kSpeedreaderFeature) &&
      page_action_controller.ActionExists(kActionShowSpeedreader)) {
    speedreader_page_action_controller_ =
        std::make_unique<page_actions::SpeedreaderPageActionController>(
            tab, page_action_controller);
    speedreader_page_action_controller_->Init();
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
  wayback_machine_tab_helper_ = CruxWaybackMachineTabHelper::MaybeCreate(tab);
  if (page_action_controller.ActionExists(kActionShowWaybackMachine)) {
    wayback_machine_page_action_controller_ =
        std::make_unique<page_actions::WaybackMachinePageActionController>(
            tab, page_action_controller);
    wayback_machine_page_action_controller_->Init();
  }
#endif  // BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
  if (page_action_controller.ActionExists(kActionShowPlaylistPageAction)) {
    playlist_page_action_controller_ =
        std::make_unique<page_actions::PlaylistPageActionController>(
            tab, page_action_controller);
    playlist_page_action_controller_->Init();
  }
#endif

#if BUILDFLAG(ENABLE_TOR)
  tor_tab_helper_ = tor::TorTabHelper::MaybeCreate(tab);
  onion_location_tab_helper_ =
      std::make_unique<tor::OnionLocationTabHelper>(tab);
  if (page_action_controller.ActionExists(kActionShowOnionLocation)) {
    onion_location_page_action_controller_ =
        std::make_unique<page_actions::OnionLocationPageActionController>(
            tab, page_action_controller);
    onion_location_page_action_controller_->Init();
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  // Created before the page action controller, which observes it.
  crux_news_tab_helper_ = CruxNewsTabHelper::MaybeCreate(tab);
  if (!profile->IsOffTheRecord() &&
      page_action_controller.ActionExists(kActionShowCruxNews)) {
    crux_news_page_action_controller_ =
        std::make_unique<page_actions::CruxNewsPageActionController>(
            tab, page_action_controller);
    crux_news_page_action_controller_->Init();
  }
#endif

  if (base::FeatureList::IsEnabled(
          image_metadata_stripper::features::kStripImageMetadataV1)) {
    stripper_upload_controller_ =
        image_metadata_stripper::FileUploadController::MaybeCreate(tab);
  }

  if (base::FeatureList::IsEnabled(
          misc_metrics::features::kCaptchaMetricsCollection)) {
    cloudflare_js_detection_tab_helper_ = misc_metrics::CaptchaMetrics::
        CloudflareJsDetectionTabHelper::MaybeCreate(tab);
  }

  page_metrics_tab_helper_ =
      std::make_unique<misc_metrics::PageMetricsTabHelper>(tab);

  sidebar_tab_helper_ = sidebar::SidebarTabHelper::MaybeCreate(tab);
  onboarding_tab_helper_ = OnboardingTabHelper::MaybeCreate(tab);
  serp_metrics_tab_helper_ =
      serp_metrics::SerpMetricsTabHelper::MaybeCreate(tab);

#if BUILDFLAG(ENABLE_LOCAL_AI)
  history_embeddings_tab_helper_ =
      history_embeddings::HistoryEmbeddingsTabHelper::MaybeCreate(tab);
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
  ads_tab_helper_ = std::make_unique<crux_ads::AdsTabHelper>(tab);
  creative_search_result_ad_tab_helper_ =
      crux_ads::CreativeSearchResultAdTabHelper::MaybeCreate(tab);
#endif

#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
  web_discovery_tab_helper_ =
      web_discovery::WebDiscoveryTabHelper::MaybeCreate(tab, *profile);
#endif

  crux_shields_tab_helper_ =
      std::make_unique<crux_shields::CruxShieldsTabHelper>(tab);
  perf_predictor_tab_helper_ =
      std::make_unique<crux_perf_predictor::PerfPredictorTabHelper>(tab);

#if BUILDFLAG(ENABLE_PLAYLIST)
  // Created before the page action controller, which observes it.
  playlist_tab_helper_ = MaybeCreatePlaylistTabHelper(tab);
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  rewards_tab_helper_ = std::make_unique<crux_rewards::RewardsTabHelper>(tab);
#endif

#if BUILDFLAG(ENABLE_WIDEVINE)
  drm_tab_helper_ = std::make_unique<CruxDrmTabHelper>(tab);
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  crux_wallet_tab_helper_ =
      std::make_unique<crux_wallet::CruxWalletTabHelper>(tab);
#endif

#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
  geolocation_permission_tab_helper_ =
      std::make_unique<CruxGeolocationPermissionTabHelper>(tab);
#endif

#if BUILDFLAG(ENABLE_REQUEST_OTR)
  if (!profile->IsOffTheRecord() &&
      base::FeatureList::IsEnabled(
          request_otr::features::kCruxRequestOTRTab)) {
    request_otr_tab_helper_ = std::make_unique<RequestOTRTabHelper>(tab);
  }
#endif

#if BUILDFLAG(IS_WIN)
  if (base::FeatureList::IsEnabled(features::kCruxWorkaroundNewWindowFlash)) {
    background_color_tab_helper_ =
        std::make_unique<BackgroundColorTabHelper>(tab);
  }
#endif
}

}  // namespace tabs
