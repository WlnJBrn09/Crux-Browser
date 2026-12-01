/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/renderer/crux_content_renderer_client.h"

#include <algorithm>
#include <memory>
#include <utility>

#include "base/containers/flat_set.h"
#include "base/feature_list.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_news/renderer/rss_link_reader.h"
#include "crux/components/crux_search/common/crux_search_utils.h"
#include "crux/components/crux_search/renderer/crux_search_render_frame_observer.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/cosmetic_filters/renderer/cosmetic_filters_js_render_frame_observer.h"
#include "crux/components/misc_metrics/renderer/web3_metrics_render_frame_observer.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/script_injector/renderer/script_injector_render_frame_observer.h"
#include "crux/components/skus/common/features.h"
#include "crux/components/skus/renderer/skus_render_frame_observer.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "crux/renderer/crux_render_frame_observer.h"
#include "crux/renderer/crux_render_thread_observer.h"
#include "chrome/common/chrome_isolated_world_ids.h"
#include "chrome/renderer/chrome_render_thread_observer.h"
#include "chrome/renderer/process_state.h"
#include "chrome/renderer/url_loader_throttle_provider_impl.h"
#include "content/public/common/isolated_world_ids.h"
#include "content/public/renderer/render_thread.h"
#include "third_party/blink/public/common/features.h"
#include "third_party/blink/public/platform/web_runtime_features.h"
#include "third_party/blink/public/web/modules/service_worker/web_service_worker_context_proxy.h"
#include "third_party/widevine/cdm/buildflags.h"
#include "url/gurl.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/common/features.h"
#include "crux/components/ai_chat/renderer/page_content_extractor.h"
#endif  // BUILDFLAG(ENABLE_AI_CHAT)

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/common/features.h"
#include "crux/components/speedreader/renderer/speedreader_render_frame_observer.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
#include "crux/components/playlist/content/renderer/playlist_render_frame_observer.h"
#include "crux/components/playlist/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/components/psst/core/common/features.h"
#include "crux/components/psst/renderer/psst_render_frame_observer.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#endif  // BUILDFLAG(ENABLE_CRUX_VPN)

#if BUILDFLAG(IS_ANDROID)
#include "crux/components/crux_mobile_subscription/renderer/android/subscription_render_frame_observer.h"
#include "crux/components/crux_origin/features.h"
#endif  // BUILDFLAG(IS_ANDROID)

#if BUILDFLAG(ENABLE_WIDEVINE)
#include "media/base/key_system_info.h"
#include "third_party/widevine/cdm/widevine_cdm_common.h"
#endif

#if BUILDFLAG(ENABLE_WEB_DISCOVERY_NATIVE)
#include "crux/components/web_discovery/common/features.h"
#include "crux/components/web_discovery/renderer/blink_document_extractor.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/common/features.h"
#include "crux/renderer/crux_wallet/crux_wallet_render_frame_observer.h"
#endif

namespace {
void MaybeRemoveWidevineSupport(
    media::GetSupportedKeySystemsCB cb,
    media::KeySystemInfos key_systems,
    base::flat_set<std::string> pending_key_systems) {
#if BUILDFLAG(ENABLE_WIDEVINE)
  auto dynamic_params = CruxRenderThreadObserver::GetDynamicParams();
  if (!dynamic_params.widevine_enabled) {
    auto to_remove = std::ranges::remove(
        key_systems, kWidevineKeySystem,
        [](const std::unique_ptr<media::KeySystemInfo>& key_system) {
          return key_system->GetBaseKeySystemName();
        });
    key_systems.erase(to_remove.begin(), to_remove.end());
  }
#endif
  cb.Run(std::move(key_systems), std::move(pending_key_systems));
}

class Web3MetricsDelegate
    : public misc_metrics::Web3MetricsRenderFrameObserver::Delegate {
 public:
  ~Web3MetricsDelegate() override = default;

  // Whether any wallet provider object is being installed into pages. The web3
  // metrics proxy has nothing to observe until one is.
  bool IsWeb3Enabled() override {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
    const auto& dynamic_params = CruxRenderThreadObserver::GetDynamicParams();
    return dynamic_params.install_window_crux_ethereum_provider ||
           dynamic_params.install_window_ethereum_provider ||
           dynamic_params.install_window_crux_cardano_provider ||
           dynamic_params.crux_use_native_solana_wallet;
#else
    return false;
#endif
  }
};

}  // namespace

CruxContentRendererClient::CruxContentRendererClient() = default;

void CruxContentRendererClient::
    SetRuntimeFeaturesDefaultsBeforeBlinkInitialization() {
  ChromeContentRendererClient::
      SetRuntimeFeaturesDefaultsBeforeBlinkInitialization();

  // Disable the fenced frames API; kFencedFrames is disabled browser-side.
  blink::WebRuntimeFeatures::EnableFencedFrames(false);
  // Disable topics APIs because kBrowsingTopics feature is disabled
  blink::WebRuntimeFeatures::EnableTopicsAPI(false);
  blink::WebRuntimeFeatures::EnableWebGPUExperimentalFeatures(false);
  blink::WebRuntimeFeatures::EnableWebNFC(false);

  // Disable the WebOTP API; kWebOTP is disabled browser-side, and
  // content/child/runtime_features.cc forwards that state to Blink only when
  // the feature is overridden by a field trial or the command line - a
  // plastered default is not an override. Without this the renderer requests
  // blink.mojom.WebOTPService, whose binder is registered only while the
  // feature is on, and the missing binder is a bad message that kills the
  // renderer. Upstream syncs UserMediaElement the same way; see
  // runtime_features.cc.
  blink::WebRuntimeFeatures::EnableWebOTP(false);

  // These features don't have dedicated WebRuntimeFeatures wrappers.
  blink::WebRuntimeFeatures::EnableFeatureFromString("AdTagging", false);
  blink::WebRuntimeFeatures::EnableFeatureFromString("DigitalGoods", false);
  if (!base::FeatureList::IsEnabled(blink::features::kFileSystemAccessAPI)) {
    blink::WebRuntimeFeatures::EnableFeatureFromString("FileSystemAccessLocal",
                                                       false);
    blink::WebRuntimeFeatures::EnableFeatureFromString(
        "FileSystemAccessAPIExperimental", false);
  }
  blink::WebRuntimeFeatures::EnableFeatureFromString("PrivateStateTokens",
                                                     false);
}

CruxContentRendererClient::~CruxContentRendererClient() = default;

void CruxContentRendererClient::RenderThreadStarted() {
  ChromeContentRendererClient::RenderThreadStarted();

  crux_observer_ = std::make_unique<CruxRenderThreadObserver>();
  content::RenderThread::Get()->AddObserver(crux_observer_.get());
}

void CruxContentRendererClient::RenderFrameCreated(
    content::RenderFrame* render_frame) {
  ChromeContentRendererClient::RenderFrameCreated(render_frame);
  auto* rfo = new CruxRenderFrameObserver(render_frame);
  auto* registry = rfo->registry();

  // Only the main frame is queried by `crux_news::FetchRssLinks`, so binding
  // a receiver on subframes would just be dead weight.
  if (render_frame->IsMainFrame()) {
    new crux_news::RssLinkReader(render_frame, registry);
  }

  if (base::FeatureList::IsEnabled(
          crux_shields::features::kCruxAdblockCosmeticFiltering)) {
    auto dynamic_params_closure = base::BindRepeating([]() {
      auto dynamic_params = CruxRenderThreadObserver::GetDynamicParams();
      return dynamic_params.de_amp_enabled;
    });

    new cosmetic_filters::CosmeticFiltersJsRenderFrameObserver(
        render_frame, ISOLATED_WORLD_ID_CRUX_INTERNAL, dynamic_params_closure);
  }

  new misc_metrics::Web3MetricsRenderFrameObserver(
      render_frame, std::make_unique<Web3MetricsDelegate>());

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  if (IsCruxWalletAvailable()) {
    new crux_wallet::CruxWalletRenderFrameObserver(
        render_frame,
        base::BindRepeating(&CruxRenderThreadObserver::GetDynamicParams));
  }
#endif

  new script_injector::ScriptInjectorRenderFrameObserver(render_frame);

  if (crux_search::IsDefaultAPIEnabled()) {
    new crux_search::CruxSearchRenderFrameObserver(
        render_frame, content::ISOLATED_WORLD_ID_GLOBAL);
  }

  if (base::FeatureList::IsEnabled(skus::features::kSkusFeature) &&
      !process_state::IsIncognitoProcess()) {
    skus::SkusRenderFrameObserver::Create(render_frame);
  }

#if BUILDFLAG(IS_ANDROID)
  bool should_create_subscription_observer = false;
#if BUILDFLAG(ENABLE_CRUX_VPN)
  should_create_subscription_observer |= crux_vpn::IsCruxVPNFeatureEnabled();
#endif  // BUILDFLAG(ENABLE_CRUX_VPN)
#if BUILDFLAG(ENABLE_AI_CHAT)
  should_create_subscription_observer |=
      ai_chat::features::IsAIChatHistoryEnabled();
#endif  // BUILDFLAG(ENABLE_AI_CHAT)
  should_create_subscription_observer |=
      base::FeatureList::IsEnabled(crux_origin::features::kCruxOrigin);
  if (should_create_subscription_observer) {
    new crux_subscription::SubscriptionRenderFrameObserver(
        render_frame, content::ISOLATED_WORLD_ID_GLOBAL);
  }
#endif  // BUILDFLAG(IS_ANDROID)

#if BUILDFLAG(ENABLE_SPEEDREADER)
  if (base::FeatureList::IsEnabled(
          speedreader::features::kSpeedreaderFeature)) {
    new speedreader::SpeedreaderRenderFrameObserver(
        render_frame, ISOLATED_WORLD_ID_CRUX_INTERNAL);
  }
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
  if (base::FeatureList::IsEnabled(playlist::features::kPlaylist) &&
      !process_state::IsIncognitoProcess()) {
    new playlist::PlaylistRenderFrameObserver(
        render_frame, base::BindRepeating([] {
          return CruxRenderThreadObserver::GetDynamicParams().playlist_enabled;
        }),
        ISOLATED_WORLD_ID_CRUX_INTERNAL);
  }
#endif  // BUILDFLAG(ENABLE_PLAYLIST)

#if BUILDFLAG(ENABLE_PSST)
  // Installs the script logging API in PSST's isolated world.
  if (base::FeatureList::IsEnabled(psst::features::kEnablePsst) &&
      !process_state::IsIncognitoProcess()) {
    new psst::PsstRenderFrameObserver(render_frame,
                                      ISOLATED_WORLD_ID_CRUX_PSST);
  }
#endif  // BUILDFLAG(ENABLE_PSST)

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (ai_chat::features::IsAIChatEnabled() &&
      !process_state::IsIncognitoProcess()) {
    new ai_chat::PageContentExtractor(render_frame, registry,
                                      content::ISOLATED_WORLD_ID_GLOBAL,
                                      ISOLATED_WORLD_ID_CRUX_INTERNAL);
  }
#endif  // BUILDFLAG(ENABLE_AI_CHAT)

#if BUILDFLAG(ENABLE_WEB_DISCOVERY_NATIVE)
  if (base::FeatureList::IsEnabled(
          web_discovery::features::kCruxWebDiscoveryNative) &&
      !process_state::IsIncognitoProcess()) {
    new web_discovery::BlinkDocumentExtractor(render_frame, registry);
  }
#endif
}

std::unique_ptr<media::KeySystemSupportRegistration>
CruxContentRendererClient::GetSupportedKeySystems(
    content::RenderFrame* render_frame,
    media::GetSupportedKeySystemsCB cb) {
  return ChromeContentRendererClient::GetSupportedKeySystems(
      render_frame, base::BindRepeating(&MaybeRemoveWidevineSupport, cb));
}

void CruxContentRendererClient::RunScriptsAtDocumentStart(
    content::RenderFrame* render_frame) {
  auto* observer =
      cosmetic_filters::CosmeticFiltersJsRenderFrameObserver::Get(render_frame);
  // Run this before any extensions
  if (observer) {
    observer->RunScriptsAtDocumentStart();
  }

#if BUILDFLAG(ENABLE_PLAYLIST)
  if (base::FeatureList::IsEnabled(playlist::features::kPlaylist)) {
    if (auto* playlist_observer =
            playlist::PlaylistRenderFrameObserver::Get(render_frame)) {
      playlist_observer->RunScriptsAtDocumentStart();
    }
  }
#endif  // BUILDFLAG(ENABLE_PLAYLIST)

  ChromeContentRendererClient::RunScriptsAtDocumentStart(render_frame);
}

void CruxContentRendererClient::RunScriptsAtDocumentEnd(
    content::RenderFrame* render_frame) {
#if BUILDFLAG(ENABLE_PLAYLIST)
  if (base::FeatureList::IsEnabled(playlist::features::kPlaylist)) {
    if (auto* playlist_observer =
            playlist::PlaylistRenderFrameObserver::Get(render_frame)) {
      playlist_observer->RunScriptsAtDocumentEnd();
    }
  }
#endif  // BUILDFLAG(ENABLE_PLAYLIST)

  ChromeContentRendererClient::RunScriptsAtDocumentEnd(render_frame);
}

void CruxContentRendererClient::WillEvaluateServiceWorkerOnWorkerThread(
    blink::WebServiceWorkerContextProxy* context_proxy,
    v8::Local<v8::Context> v8_context,
    int64_t service_worker_version_id,
    const GURL& service_worker_scope,
    const GURL& script_url,
    const blink::ServiceWorkerToken& service_worker_token) {
  crux_search_service_worker_holder_.WillEvaluateServiceWorkerOnWorkerThread(
      context_proxy, v8_context, service_worker_version_id,
      service_worker_scope, script_url);
  ChromeContentRendererClient::WillEvaluateServiceWorkerOnWorkerThread(
      context_proxy, v8_context, service_worker_version_id,
      service_worker_scope, script_url, service_worker_token);
}

void CruxContentRendererClient::WillDestroyServiceWorkerContextOnWorkerThread(
    v8::Local<v8::Context> v8_context,
    int64_t service_worker_version_id,
    const GURL& service_worker_scope,
    const GURL& script_url,
    const blink::ServiceWorkerToken& service_worker_token) {
  crux_search_service_worker_holder_
      .WillDestroyServiceWorkerContextOnWorkerThread(
          v8_context, service_worker_version_id, service_worker_scope,
          script_url);
  ChromeContentRendererClient::WillDestroyServiceWorkerContextOnWorkerThread(
      v8_context, service_worker_version_id, service_worker_scope, script_url,
      service_worker_token);
}

std::unique_ptr<blink::URLLoaderThrottleProvider>
CruxContentRendererClient::CreateURLLoaderThrottleProvider(
    blink::URLLoaderThrottleProviderType provider_type) {
  return URLLoaderThrottleProviderImpl::Create(provider_type, this,
                                               browser_interface_broker_.get());
}

bool CruxContentRendererClient::IsOnionAllowed() const {
  return crux_observer_->IsOnionAllowed();
}

bool CruxContentRendererClient::IsBackupResultsProcess() const {
  return crux_observer_ && crux_observer_->IsBackupResultsProcess();
}

#if BUILDFLAG(ENABLE_CRUX_WALLET)
bool CruxContentRendererClient::IsCruxWalletAvailable() const {
  return crux_observer_ && crux_observer_->IsCruxWalletAvailable();
}
#endif
