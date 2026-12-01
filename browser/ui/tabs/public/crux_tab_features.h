// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_TABS_PUBLIC_CRUX_TAB_FEATURES_H_
#define CRUX_BROWSER_UI_TABS_PUBLIC_CRUX_TAB_FEATURES_H_

#include <memory>

#include "base/callback_list.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/crux_wayback_machine/buildflags/buildflags.h"
#include "crux/components/containers/buildflags/buildflags.h"
#include "crux/components/local_ai/buildflags/buildflags.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/request_otr/common/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "build/build_config.h"
#include "chrome/browser/ui/tabs/public/tab_features.h"
#include "third_party/widevine/cdm/buildflags.h"

class CruxWaybackMachineTabHelper;
class Profile;

namespace crux_perf_predictor {
class PerfPredictorTabHelper;
}  // namespace crux_perf_predictor

namespace content {
class WebContents;
}  // namespace content

namespace playlist {
class PlaylistTabHelper;
}  // namespace playlist

namespace image_metadata_stripper {
class FileUploadController;
}  // namespace image_metadata_stripper

namespace tor {
class OnionLocationTabHelper;
class TorTabHelper;
}  // namespace tor

#if BUILDFLAG(ENABLE_AI_CHAT)
namespace ai_chat {
class AIChatTabHelper;
class TabDataWebContentsObserver;
class WebMcpInjector;
}  // namespace ai_chat
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
namespace containers {
class ContainerTabTracker;
}
namespace page_actions {
class PartitionedStoragePageActionController;
}
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/browser/ui/views/page_action/speedreader_page_action_controller.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
#include "crux/browser/ui/views/page_action/wayback_machine_page_action_controller.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
#include "crux/browser/ui/views/page_action/playlist_page_action_controller.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/browser/ui/views/page_action/psst_action_controller.h"
namespace psst {
class PsstTabWebContentsObserver;
}
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/ui/views/page_action/onion_location_page_action_controller.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/browser/ui/views/page_action/crux_news_page_action_controller.h"
#endif

namespace tabs {

class ContentsObservingTabFeature;
class TabInterface;

class CruxTabFeatures : public TabFeatures {
 public:
  static CruxTabFeatures* FromTabFeatures(TabFeatures* tab_features);
  CruxTabFeatures();
  ~CruxTabFeatures() override;

  void Init(TabInterface& tab, Profile* profile) override;

#if BUILDFLAG(ENABLE_PSST)
  psst::PsstTabWebContentsObserver* psst_web_contents_observer() {
    return psst_web_contents_observer_.get();
  }
  page_actions::PsstActionController* psst_page_action_controller() {
    return psst_action_controller_.get();
  }
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
  page_actions::PartitionedStoragePageActionController*
  partitioned_storage_page_action_controller() {
    return partitioned_storage_page_action_controller_.get();
  }
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
  page_actions::SpeedreaderPageActionController*
  speedreader_page_action_controller() {
    return speedreader_page_action_controller_.get();
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
  page_actions::WaybackMachinePageActionController*
  wayback_machine_page_action_controller() {
    return wayback_machine_page_action_controller_.get();
  }
#endif

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
  page_actions::PlaylistPageActionController*
  playlist_page_action_controller() {
    return playlist_page_action_controller_.get();
  }
#endif

#if BUILDFLAG(ENABLE_TOR)
  page_actions::OnionLocationPageActionController*
  onion_location_page_action_controller() {
    return onion_location_page_action_controller_.get();
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  page_actions::CruxNewsPageActionController*
  crux_news_page_action_controller() {
    return crux_news_page_action_controller_.get();
  }
#endif

 private:
  void OnWillDiscardContents(TabInterface* tab,
                             content::WebContents* old_contents,
                             content::WebContents* new_contents);

  base::CallbackListSubscription will_discard_contents_subscription_;

  // The main controller which takes care of stripping metadata from images
  // for the upload flow.
  std::unique_ptr<image_metadata_stripper::FileUploadController>
      stripper_upload_controller_;

  // Records Cloudflare javascript-detection script loads.
  std::unique_ptr<ContentsObservingTabFeature>
      cloudflare_js_detection_tab_helper_;

#if BUILDFLAG(IS_WIN)
  // Avoids a white flash on new tabs.
  std::unique_ptr<ContentsObservingTabFeature> background_color_tab_helper_;
#endif  // BUILDFLAG(IS_WIN)

  // Records page and media session metrics.
  std::unique_ptr<ContentsObservingTabFeature> page_metrics_tab_helper_;

#if BUILDFLAG(ENABLE_REQUEST_OTR)
  // Shows an infobar while browsing a site off the record at its request.
  std::unique_ptr<ContentsObservingTabFeature> request_otr_tab_helper_;
#endif  // BUILDFLAG(ENABLE_REQUEST_OTR)

  // Opens the Leo panel once for users in the sidebar test.
  std::unique_ptr<ContentsObservingTabFeature> sidebar_tab_helper_;
  // Highlights the Crux Shields icon once for new users.
  std::unique_ptr<ContentsObservingTabFeature> onboarding_tab_helper_;

  // Records searches. Null when SERP metrics are disabled or off the record.
  std::unique_ptr<ContentsObservingTabFeature> serp_metrics_tab_helper_;
#if BUILDFLAG(ENABLE_LOCAL_AI)
  // Hands history visits to the semantic history search index. Null when the
  // profile has no index.
  std::unique_ptr<ContentsObservingTabFeature> history_embeddings_tab_helper_;
#endif  // BUILDFLAG(ENABLE_LOCAL_AI)
#if BUILDFLAG(ENABLE_CRUX_ADS)
  // Notifies the ads service of tab events.
  std::unique_ptr<ContentsObservingTabFeature> ads_tab_helper_;
  // Handles search result ads. Null off the record.
  std::unique_ptr<ContentsObservingTabFeature>
      creative_search_result_ad_tab_helper_;
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
  // Offers and runs Web Discovery. Null outside regular profiles.
  std::unique_ptr<ContentsObservingTabFeature> web_discovery_tab_helper_;
#endif  // BUILDFLAG(ENABLE_WEB_DISCOVERY)
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  // Detects the Rewards creator of the page.
  std::unique_ptr<ContentsObservingTabFeature> rewards_tab_helper_;
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
#if BUILDFLAG(ENABLE_CRUX_NEWS)
  // Finds the page's Crux News feeds. Null off the record. Declared before the
  // page action controllers that observe it.
  std::unique_ptr<ContentsObservingTabFeature> crux_news_tab_helper_;
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  // Serves the wallet providers of the tab's frames.
  std::unique_ptr<ContentsObservingTabFeature> crux_wallet_tab_helper_;
#endif
#if BUILDFLAG(ENABLE_SPEEDREADER)
  // Distills the page. Null when the Speedreader feature is off or the profile
  // has no Speedreader service. Declared before the page action controller
  // that observes it.
  std::unique_ptr<ContentsObservingTabFeature> speedreader_tab_helper_;
#endif
#if BUILDFLAG(ENABLE_WIDEVINE)
  // Offers to enable Widevine when the page asks for it.
  std::unique_ptr<ContentsObservingTabFeature> drm_tab_helper_;
#endif  // BUILDFLAG(ENABLE_WIDEVINE)
  // Estimates the bandwidth that Shields saves.
  std::unique_ptr<crux_perf_predictor::PerfPredictorTabHelper>
      perf_predictor_tab_helper_;
#if BUILDFLAG(ENABLE_PLAYLIST)
  // Finds and saves the page's media. Null when Playlist is unavailable.
  // Declared before the page action controller that observes it.
  std::unique_ptr<playlist::PlaylistTabHelper> playlist_tab_helper_;
#endif
#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
  // Looks up Wayback Machine snapshots. Null when disabled. Declared before
  // the page action controller that observes it.
  std::unique_ptr<CruxWaybackMachineTabHelper> wayback_machine_tab_helper_;
#endif  // BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
#if BUILDFLAG(ENABLE_TOR)
  // Retries Tor navigations while the Tor process is not ready. Null outside
  // Tor profiles.
  std::unique_ptr<tor::TorTabHelper> tor_tab_helper_;
  // Holds the page's Onion-Location. Declared before the page action
  // controller that reads it.
  std::unique_ptr<tor::OnionLocationTabHelper> onion_location_tab_helper_;
#endif  // BUILDFLAG(ENABLE_TOR)
  // Holds the Shields state for the page shown in the tab.
  std::unique_ptr<ContentsObservingTabFeature> crux_shields_tab_helper_;
#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
  // Records whether the page asked for high accuracy geolocation.
  std::unique_ptr<ContentsObservingTabFeature>
      geolocation_permission_tab_helper_;
#endif  // BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)

#if BUILDFLAG(ENABLE_AI_CHAT)
  // Provides the tab's content to AI Chat. Null when AI Chat is not allowed.
  std::unique_ptr<ai_chat::AIChatTabHelper> ai_chat_tab_helper_;
  std::unique_ptr<ai_chat::TabDataWebContentsObserver> tab_data_observer_;
  std::unique_ptr<ai_chat::WebMcpInjector> web_mcp_injector_;
#endif
#if BUILDFLAG(ENABLE_PSST)
  std::unique_ptr<psst::PsstTabWebContentsObserver> psst_web_contents_observer_;
  std::unique_ptr<page_actions::PsstActionController> psst_action_controller_;
#endif
#if BUILDFLAG(ENABLE_CONTAINERS)
  std::unique_ptr<containers::ContainerTabTracker> container_tab_tracker_;
  std::unique_ptr<page_actions::PartitionedStoragePageActionController>
      partitioned_storage_page_action_controller_;
#endif
#if BUILDFLAG(ENABLE_SPEEDREADER)
  std::unique_ptr<page_actions::SpeedreaderPageActionController>
      speedreader_page_action_controller_;
#endif
#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
  std::unique_ptr<page_actions::WaybackMachinePageActionController>
      wayback_machine_page_action_controller_;
#endif
#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
  std::unique_ptr<page_actions::PlaylistPageActionController>
      playlist_page_action_controller_;
#endif
#if BUILDFLAG(ENABLE_TOR)
  std::unique_ptr<page_actions::OnionLocationPageActionController>
      onion_location_page_action_controller_;
#endif
#if BUILDFLAG(ENABLE_CRUX_NEWS)
  std::unique_ptr<page_actions::CruxNewsPageActionController>
      crux_news_page_action_controller_;
#endif
};

}  // namespace tabs
#endif  // CRUX_BROWSER_UI_TABS_PUBLIC_CRUX_TAB_FEATURES_H_
