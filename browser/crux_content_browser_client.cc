/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_content_browser_client.h"

#include <algorithm>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "base/check.h"
#include "base/check_op.h"
#include "base/command_line.h"
#include "base/feature_list.h"
#include "base/functional/bind.h"
#include "base/memory/scoped_refptr.h"
#include "base/strings/strcat.h"
#include "base/strings/string_number_conversions.h"
#include "base/system/sys_info.h"
#include "crux/browser/bluetooth/crux_bluetooth_delegate.h"
#include "crux/browser/crux_account/crux_account_navigation_throttle.h"
#include "crux/browser/crux_browser_features.h"
#include "crux/browser/crux_browser_main_extra_parts.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/browser/crux_search/backup_results_navigation_throttle.h"
#include "crux/browser/crux_search/backup_results_service_factory.h"
#include "crux/browser/crux_shields/crux_shields_settings_service_factory.h"
#include "crux/browser/crux_shields/crux_shields_web_contents_observer.h"
#include "crux/browser/crux_stats/first_run_util.h"
#include "crux/browser/cosmetic_filters/cosmetic_filters_tab_helper.h"
#include "crux/browser/debounce/debounce_service_factory.h"
#include "crux/browser/ephemeral_storage/ephemeral_storage_service_factory.h"
#include "crux/browser/ephemeral_storage/ephemeral_storage_tab_helper.h"
#include "crux/browser/misc_metrics/process_misc_metrics.h"
#include "crux/browser/net/crux_proxying_url_loader_factory.h"
#include "crux/browser/net/crux_proxying_web_socket.h"
#include "crux/browser/net/features.h"
#include "crux/browser/new_tab/new_tab_shows_navigation_throttle.h"
#include "crux/browser/profiles/crux_renderer_updater.h"
#include "crux/browser/profiles/crux_renderer_updater_factory.h"
#include "crux/browser/skus/skus_service_factory.h"
#include "crux/browser/ui/crux_ui_features.h"
#include "crux/browser/ui/crux_mouse/crux_mouse_prefs.h"
#include "crux/browser/ui/webui/skus_internals_ui.h"
#include "crux/browser/updater/buildflags.h"
#include "crux/browser/url_sanitizer/url_sanitizer_service_factory.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/body_sniffer/body_sniffer_throttle.h"
#include "crux/components/crux_account/features.h"
#include "crux/components/crux_account/mojom/crux_account.mojom.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_education/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "crux/components/crux_origin/mojom/crux_origin_settings.mojom.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_search/browser/backup_results_service.h"
#include "crux/components/crux_search/browser/crux_search_default_host.h"
#include "crux/components/crux_search/browser/crux_search_default_host_private.h"
#include "crux/components/crux_search/browser/crux_search_fallback_host.h"
#include "crux/components/crux_search/common/crux_search_default.mojom.h"
#include "crux/components/crux_search/common/crux_search_fallback.mojom.h"
#include "crux/components/crux_search/common/crux_search_utils.h"
#include "crux/components/crux_shields/content/browser/crux_shields_util.h"
#include "crux/components/crux_shields/content/browser/domain_block_navigation_throttle.h"
#include "crux/components/crux_shields/core/browser/ad_block_engine_wrapper.h"
#include "crux/components/crux_shields/core/browser/ad_block_service.h"
#include "crux/components/crux_shields/core/browser/crux_shields_settings_service.h"
#include "crux/components/crux_shields/core/common/crux_shield_constants.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_shields/core/common/shields_settings.mojom.h"
#include "crux/components/crux_user_agent/browser/crux_user_agent_exceptions.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/components/containers/buildflags/buildflags.h"
#include "crux/components/cosmetic_filters/browser/cosmetic_filters_resources.h"
#include "crux/components/cosmetic_filters/common/cosmetic_filters.mojom.h"
#include "crux/components/de_amp/browser/de_amp_body_handler.h"
#include "crux/components/debounce/content/browser/debounce_navigation_throttle.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/global_privacy_control/global_privacy_control_utils.h"
#include "crux/components/google_sign_in_permission/google_sign_in_permission_throttle.h"
#include "crux/components/google_sign_in_permission/google_sign_in_permission_util.h"
#include "crux/components/local_ai/buildflags/buildflags.h"
#include "crux/components/ntp_background_images/browser/mojom/ntp_background_images.mojom.h"
#include "crux/components/password_strength_meter/password_strength_meter.mojom.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/query_filter/browser/query_filter_throttle.h"
#include "crux/components/request_otr/common/buildflags/buildflags.h"
#include "crux/components/skus/common/features.h"
#include "crux/components/skus/common/skus_internals.mojom.h"
#include "crux/components/skus/common/skus_sdk.mojom.h"
#include "crux/components/skus/common/skus_utils.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/traffic_control/buildflags/buildflags.h"
#include "crux/components/translate/core/common/crux_translate_switches.h"
#include "crux/components/url_sanitizer/core/browser/url_sanitizer_service.h"
#include "crux/components/v8/buildflags/buildflags.h"
#include "crux/grit/crux_generated_resources.h"
#include "crux/third_party/blink/renderer/crux_farbling_constants.h"
#include "crux/ui/webui/crux_color_change_listener/crux_color_change_handler.h"
#include "build/build_config.h"
#include "chrome/browser/bluetooth/chrome_bluetooth_delegate_impl_client.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/chrome_browser_interface_binders.h"
#include "chrome/browser/chrome_browser_main.h"
#include "chrome/browser/chrome_content_browser_client.h"
#include "chrome/browser/content_settings/cookie_settings_factory.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/profiles/profile_io_data.h"
#include "chrome/browser/search_engines/template_url_service_factory.h"
#include "chrome/common/url_constants.h"
#include "chrome/grit/branded_strings.h"
#include "components/content_settings/browser/page_specific_content_settings.h"
#include "components/content_settings/core/browser/host_content_settings_map.h"
#include "components/embedder_support/switches.h"
#include "components/prefs/pref_service.h"
#include "components/tabs/public/tab_interface.h"
#include "components/user_prefs/user_prefs.h"
#include "components/version_info/version_info.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/browser_task_traits.h"
#include "content/public/browser/browser_thread.h"
#include "content/public/browser/browser_url_handler.h"
#include "content/public/browser/navigation_handle.h"
#include "content/public/browser/navigation_throttle_registry.h"
#include "content/public/browser/render_frame_host.h"
#include "content/public/browser/render_process_host.h"
#include "content/public/browser/security_principal.h"
#include "content/public/browser/service_worker_version_base_info.h"
#include "content/public/browser/site_instance.h"
#include "content/public/browser/storage_partition.h"
#include "content/public/browser/weak_document_ptr.h"
#include "content/public/browser/web_ui_browser_interface_broker_registry.h"
#include "content/public/browser/web_ui_controller_interface_binder.h"
#include "content/public/common/content_client.h"
#include "content/public/common/content_switches.h"
#include "content/public/common/url_constants.h"
#include "extensions/buildflags/buildflags.h"
#include "mojo/public/cpp/bindings/pending_associated_receiver.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/remote.h"
#include "mojo/public/cpp/bindings/self_owned_associated_receiver.h"
#include "mojo/public/cpp/bindings/self_owned_receiver.h"
#include "net/base/net_errors.h"
#include "net/base/registry_controlled_domains/registry_controlled_domain.h"
#include "net/cookies/site_for_cookies.h"
#include "services/network/public/mojom/network_context.mojom.h"
#include "services/network/public/mojom/web_transport.mojom.h"
#include "services/network/public/mojom/websocket.mojom.h"
#include "services/service_manager/public/cpp/binder_registry.h"
#include "third_party/blink/public/common/associated_interfaces/associated_interface_registry.h"
#include "third_party/blink/public/common/features.h"
#include "third_party/blink/public/common/loader/url_loader_throttle.h"
#include "third_party/blink/public/common/switches.h"
#include "third_party/blink/public/mojom/webpreferences/web_preferences.mojom.h"
#include "third_party/widevine/cdm/buildflags.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"
#include "ui/webui/resources/cr_components/color_change_listener/color_change_listener.mojom.h"
#include "url/origin.h"

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/hid/crux_hid_delegate.h"
#include "crux/browser/ui/geolocation/crux_geolocation_permission_tab_helper.h"
#include "crux/browser/ui/webui/crux_new_tab_page_refresh/crux_new_tab_page.mojom.h"
#include "crux/browser/ui/webui/crux_new_tab_page_refresh/crux_new_tab_page_ui.h"
#include "crux/browser/ui/webui/crux_settings_ui.h"
#include "crux/browser/ui/webui/crux_shields/shields_panel_ui.h"
#include "crux/browser/ui/webui/crux_welcome_page/crux_welcome_page.mojom.h"
#include "crux/browser/ui/webui/crux_welcome_page/crux_welcome_page_ui.h"
#include "crux/browser/ui/webui/new_tab_page/crux_new_tab_ui.h"
#include "crux/browser/ui/webui/private_new_tab_page/crux_private_new_tab_ui.h"
#include "crux/components/crux_new_tab_ui/crux_new_tab_page.mojom.h"
#include "crux/components/crux_private_new_tab_ui/common/crux_private_new_tab.mojom.h"
#endif  // !BUILDFLAG(IS_ANDROID)

#if BUILDFLAG(ENABLE_LOCAL_AI)
#include "crux/browser/speech/on_device_speech_recognition_controller.h"
#include "crux/browser/ui/webui/history_embeddings/history_embeddings.mojom.h"
#include "crux/browser/ui/webui/history_embeddings/history_embeddings_handler.h"
#include "crux/browser/ui/webui/local_ai/on_device_speech_recognition_worker_ui.h"
#include "crux/components/local_ai/content/no_network_connection_allowlist_throttle.h"
#include "crux/components/local_ai/core/features.h"
#include "crux/components/local_ai/core/on_device_speech_recognition.mojom.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/ui/webui/ads_internals/ads_internals_ui.h"
#include "crux/components/services/bat_ads/public/interfaces/bat_ads.mojom.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_service_factory.h"
#include "crux/browser/ui/webui/crux_rewards/rewards_page_ui.h"
#include "crux/components/crux_rewards/content/rewards_protocol_navigation_throttle.h"
#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/webui/crux_rewards/rewards_page_top_ui.h"
#endif  // !BUILDFLAG(IS_ANDROID)
#endif  // !BUILDFLAG(ENABLE_CRUX_REWARDS)

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/crux_wallet/crux_wallet_context_utils.h"
#include "crux/browser/crux_wallet/crux_wallet_provider_delegate_impl.h"
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#include "crux/browser/crux_wallet/crux_wallet_tab_helper.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/common_utils.h"
#include "crux/components/decentralized_dns/content/decentralized_dns_navigation_throttle.h"
#endif

#if BUILDFLAG(ENABLE_REQUEST_OTR)
#include "crux/browser/request_otr/request_otr_service_factory.h"
#include "crux/components/request_otr/browser/request_otr_navigation_throttle.h"
#include "crux/components/request_otr/browser/request_otr_storage_tab_helper.h"
#endif

using blink::web_pref::WebPreferences;
using crux_shields::CruxShieldsWebContentsObserver;
using content::BrowserThread;
using content::ContentBrowserClient;
using content::RenderFrameHost;
using content::WebContents;

#if BUILDFLAG(ENABLE_EXTENSIONS)
#include "chrome/browser/extensions/chrome_content_browser_client_extensions_part.h"
#include "extensions/browser/extension_registry.h"

using extensions::ChromeContentBrowserClientExtensionsPart;
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS_CORE)
#include "extensions/common/constants.h"
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/browser/ai_chat/ai_chat_service_factory.h"
#include "crux/browser/ui/webui/ai_chat/ai_chat_ui.h"
#include "crux/browser/ui/webui/ai_chat/ai_chat_untrusted_conversation_ui.h"
#include "crux/components/ai_chat/content/browser/ai_chat_crux_search_throttle.h"
#include "crux/components/ai_chat/content/browser/ai_chat_throttle.h"
#include "crux/components/ai_chat/core/browser/utils.h"
#include "crux/components/ai_chat/core/common/features.h"
#include "crux/components/ai_chat/core/common/mojom/ai_chat.mojom.h"
#include "crux/components/ai_chat/core/common/mojom/bookmarks.mojom.h"
#include "crux/components/ai_chat/core/common/mojom/common.mojom.h"
#include "crux/components/ai_chat/core/common/mojom/customization_settings.mojom.h"
#include "crux/components/ai_chat/core/common/mojom/history.mojom.h"
#include "crux/components/ai_chat/core/common/mojom/ollama.mojom.h"
#include "crux/components/ai_chat/core/common/mojom/settings_helper.mojom.h"
#include "crux/components/ai_chat/core/common/mojom/tab_tracker.mojom.h"
#include "crux/components/ai_chat/core/common/mojom/untrusted_frame.mojom.h"
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
#include "crux/components/containers/content/browser/storage_partition_utils.h"
#include "crux/components/containers/core/common/features.h"
#include "crux/components/containers/core/mojom/containers.mojom.h"
#endif
#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
#include "crux/browser/traffic_control/traffic_control_navigation_throttle.h"
#include "crux/browser/traffic_control/traffic_control_service_factory.h"
#include "crux/components/traffic_control/core/common/features.h"
#include "crux/components/traffic_control/core/mojom/traffic_control.mojom.h"
#endif

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/split_view/split_view_link_navigation_throttle.h"
#include "crux/browser/ui/webui/crux_account/crux_account_ui_desktop.h"
#include "crux/components/crux_account/mojom/crux_account.mojom.h"
#include "crux/components/commands/common/commands.mojom.h"
#include "crux/components/commands/common/features.h"
#include "ui/webui/resources/cr_components/theme_color_picker/theme_color_picker.mojom.h"
#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/browser/ui/ai_chat/utils.h"
#endif
#else
#include "crux/browser/ui/webui/crux_account/crux_account_ui_android.h"
#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/browser/android/ai_chat_iap_subscription_android.h"
#endif
#include "crux/components/crux_origin/features.h"
#include "crux/components/crux_origin/origin_iap_subscription.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/net/onion_origin_header_client.h"
#include "crux/browser/tor/tor_profile_service_factory.h"
#include "crux/components/tor/common/onion_domain_throttle.h"
#include "crux/components/tor/onion_location_navigation_throttle.h"
#include "crux/components/tor/tor_navigation_throttle.h"
#include "net/base/url_util.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/browser/speedreader/speedreader_service_factory.h"
#include "crux/browser/ui/speedreader/speedreader_tab_helper.h"
#include "crux/components/speedreader/speedreader_body_distiller.h"
#include "crux/components/speedreader/speedreader_distilled_page_producer.h"
#include "crux/components/speedreader/speedreader_util.h"
#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/webui/speedreader/speedreader_toolbar_ui.h"
#include "crux/components/speedreader/common/speedreader_toolbar.mojom.h"
#endif
#endif

#if BUILDFLAG(ENABLE_WIDEVINE)
#include "crux/browser/widevine/crux_drm_tab_helper.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#include "crux/browser/ui/webui/crux_vpn/vpn_panel_ui.h"
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#include "crux/components/crux_vpn/common/mojom/crux_vpn.mojom.h"
#endif

#if BUILDFLAG(IS_ANDROID)
#include "base/files/memory_mapped_file.h"
#include "crux/browser/ui/webui/new_tab_takeover/android/new_tab_takeover_ui.h"
#include "chrome/common/chrome_descriptors_android.h"
#include "content/public/browser/posix_file_descriptor_info.h"
#include "ui/base/resource/resource_bundle_android.h"
#endif  // BUILDFLAG(IS_ANDROID)

#if !BUILDFLAG(IS_ANDROID)
#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/browser/ui/webui/crux_news/crux_news_ui.h"
#include "crux/browser/ui/webui/crux_news_internals/crux_news_internals_ui.h"
#include "crux/components/crux_news/common/crux_news.mojom.h"
#include "crux/components/crux_news/common/features.h"
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_shields/core/common/crux_shields_panel.mojom.h"
#include "components/omnibox/browser/searchbox.mojom.h"
#endif  // !BUILDFLAG(IS_ANDROID)

#if BUILDFLAG(ENABLE_PLAYLIST)
#include "crux/components/playlist/content/browser/playlist_background_web_contents_helper.h"
#include "crux/components/playlist/content/browser/playlist_media_handler.h"
#include "crux/components/playlist/core/common/features.h"
#include "crux/components/playlist/core/common/mojom/playlist.mojom.h"
#endif  // BUILDFLAG(ENABLE_PLAYLIST)

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
#include "crux/browser/ui/webui/playlist_ui.h"
#endif  // BUILDFLAG(ENABLE_PLAYLIST_WEBUI)

#if BUILDFLAG(ENABLE_CRUX_EDUCATION)
#include "crux/browser/ui/webui/crux_education/crux_education_page_ui.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/browser/psst/psst_log_receiver.h"
#include "crux/browser/ui/webui/psst/crux_psst_dialog_ui.h"
#include "crux/components/psst/core/common/features.h"
#include "crux/components/psst/core/common/psst_ui_common.mojom-shared.h"
#endif

#if BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
#include "crux/browser/ui/webui/crux_origin_startup/crux_origin_startup_ui.h"
#include "crux/components/crux_origin/mojom/crux_origin_startup.mojom.h"
#endif

#if BUILDFLAG(IS_WIN)
#include "crux/components/windows_recall/windows_recall.h"
#endif

#if BUILDFLAG(ENABLE_OMAHA4)
#include "crux/browser/crux_browser_main_extra_parts_p3a.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/browser/ui/webui/email_aliases/email_aliases_panel_ui.h"
#include "crux/browser/ui/webui/email_aliases/email_aliases_promo_ui.h"
#include "crux/components/email_aliases/email_aliases.mojom.h"
#include "crux/components/email_aliases/features.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/ui/webui/crux_wallet/wallet_page/wallet_page_ui.h"
#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/webui/crux_wallet/ledger/ledger_ui.h"
#include "crux/browser/ui/webui/crux_wallet/polkadot/polkadot_ui.h"
#include "crux/browser/ui/webui/crux_wallet/wallet_panel/wallet_panel_ui.h"
#include "crux/components/crux_wallet/common/ledger_bridge.mojom.h"
#include "crux/components/crux_wallet/common/polkadot_bridge.mojom.h"
#endif
#if BUILDFLAG(ENABLE_SNAP)
#include "crux/browser/ui/webui/crux_wallet/snaps_container/snaps_container_ui.h"
#endif
#endif

namespace {

void BindCosmeticFiltersResourcesOnTaskRunner(
    mojo::PendingReceiver<cosmetic_filters::mojom::CosmeticFiltersResources>
        receiver,
    crux_shields::AdBlockEngineWrapper* engine_wrapper) {
  mojo::MakeSelfOwnedReceiver(
      std::make_unique<cosmetic_filters::CosmeticFiltersResources>(
          engine_wrapper),
      std::move(receiver));
}

void BindCosmeticFiltersResources(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<cosmetic_filters::mojom::CosmeticFiltersResources>
        receiver) {
  g_crux_browser_process->ad_block_service()->AsyncCall(base::BindOnce(
      &BindCosmeticFiltersResourcesOnTaskRunner, std::move(receiver)));
}

void BindCruxSearchFallbackHost(
    content::ChildProcessId process_id,
    mojo::PendingAssociatedReceiver<crux_search::mojom::CruxSearchFallback>
        receiver) {
  content::RenderProcessHost* render_process_host =
      content::RenderProcessHost::FromID(process_id);
  if (!render_process_host) {
    return;
  }

  content::BrowserContext* context = render_process_host->GetBrowserContext();
  auto* backup_results_service =
      crux_search::BackupResultsServiceFactory::GetForBrowserContext(context);
  mojo::MakeSelfOwnedAssociatedReceiver(
      std::make_unique<crux_search::CruxSearchFallbackHost>(
          backup_results_service),
      std::move(receiver));
}

void BindWeb3Metrics(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<misc_metrics::mojom::Web3Metrics> receiver) {
  if (!g_crux_browser_process->process_misc_metrics()) {
    return;
  }
  g_crux_browser_process->process_misc_metrics()->web3_metrics().BindReceiver(
      std::move(receiver));
}

void BindCruxSearchDefaultHost(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<crux_search::mojom::CruxSearchDefault> receiver) {
  const GURL& frame_host_url = frame_host->GetLastCommittedURL();
  if (!crux_search::IsAllowedHost(frame_host_url)) {
    return;
  }
  auto* context = frame_host->GetBrowserContext();
  auto* profile = Profile::FromBrowserContext(context);
  if (profile->IsRegularProfile()) {
    auto* template_url_service =
        TemplateURLServiceFactory::GetForProfile(profile);
    mojo::MakeSelfOwnedReceiver(
        std::make_unique<crux_search::CruxSearchDefaultHost>(
            frame_host->GetLastCommittedURL().host(), template_url_service,
            profile->GetPrefs()),
        std::move(receiver));
  } else {
    // Dummy API which always returns false for private contexts.
    mojo::MakeSelfOwnedReceiver(
        std::make_unique<crux_search::CruxSearchDefaultHostPrivate>(),
        std::move(receiver));
  }
}

#if BUILDFLAG(IS_ANDROID) && BUILDFLAG(ENABLE_AI_CHAT)
void BindIAPSubscription(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<ai_chat::mojom::IAPSubscription> receiver) {
  const GURL& frame_host_url = frame_host->GetLastCommittedURL();
  if (!skus::IsSafeOrigin(frame_host_url)) {
    return;
  }
  auto* context = frame_host->GetBrowserContext();
  auto* profile = Profile::FromBrowserContext(context);
  mojo::MakeSelfOwnedReceiver(
      std::make_unique<ai_chat::AIChatIAPSubscription>(profile->GetPrefs()),
      std::move(receiver));
}
#endif

#if BUILDFLAG(IS_ANDROID)
void BindOriginIAPSubscription(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<crux_origin::mojom::OriginIAPSubscription>
        receiver) {
  const GURL& frame_host_url = frame_host->GetLastCommittedURL();
  if (!skus::IsSafeOrigin(frame_host_url)) {
    return;
  }
  auto* context = frame_host->GetBrowserContext();
  auto* profile = Profile::FromBrowserContext(context);
  mojo::MakeSelfOwnedReceiver(
      std::make_unique<crux_origin::OriginIAPSubscription>(
          profile->GetPrefs()),
      std::move(receiver));
}
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
void MaybeBindCruxVpnImpl(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<crux_vpn::mojom::ServiceHandler> receiver) {
  const GURL& frame_host_url = frame_host->GetLastCommittedURL();
  if (!skus::IsSafeOrigin(frame_host_url)) {
    return;
  }
  auto* context = frame_host->GetBrowserContext();
  crux_vpn::CruxVpnServiceFactory::BindForContext(context,
                                                    std::move(receiver));
}
#endif
void MaybeBindSkusSdkImpl(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<skus::mojom::SkusService> receiver) {
  const GURL& frame_host_url = frame_host->GetLastCommittedURL();
  if (!skus::IsSafeOrigin(frame_host_url)) {
    return;
  }
  auto* context = frame_host->GetBrowserContext();
  skus::SkusServiceFactory::BindForContext(context, std::move(receiver));
}

void MaybeBindColorChangeHandler(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<color_change_listener::mojom::PageHandler> receiver) {
  const GURL& frame_host_url = frame_host->GetLastCommittedURL();

  // Only supported on chrome://, chrome-untrusted:// and chrome-extension://
  // urls
  bool is_supported_scheme =
      frame_host_url.SchemeIs(content::kChromeUIScheme) ||
      frame_host_url.SchemeIs(content::kChromeUIUntrustedScheme);
#if BUILDFLAG(ENABLE_EXTENSIONS_CORE)
  is_supported_scheme |= frame_host_url.SchemeIs(extensions::kExtensionScheme);
#endif
  if (!is_supported_scheme) {
    return;
  }

  ui::CruxColorChangeHandler::BindInterface(
      content::WebContents::FromRenderFrameHost(frame_host),
      std::move(receiver));
}

bool IsJsBlockingEnforced(content::BrowserContext* browser_context,
                          const GURL& url) {
  Profile* profile = Profile::FromBrowserContext(browser_context);
  auto* settings_service =
      CruxShieldsSettingsServiceFactory::GetForProfile(profile);
  if (!settings_service) {
    return false;
  }

  return settings_service->IsJsBlockingEnforced(url);
}

#if BUILDFLAG(ENABLE_TOR)
bool IsOnionAllowed(content::BrowserContext* browser_context) {
  if (!browser_context) {
    return true;
  }
  return browser_context->IsTor();
}
#endif  // BUILDFLAG(ENABLE_TOR)

bool ShouldBlockOnionRequest(content::BrowserContext* browser_context,
                             const GURL& url) {
#if BUILDFLAG(ENABLE_TOR)
  if (!IsOnionAllowed(browser_context) && net::IsOnion(url)) {
    return true;
  }
#endif
  return false;
}

}  // namespace

CruxContentBrowserClient::CruxContentBrowserClient() = default;

CruxContentBrowserClient::~CruxContentBrowserClient() = default;

std::unique_ptr<content::BrowserMainParts>
CruxContentBrowserClient::CreateBrowserMainParts(bool is_integration_test) {
  std::unique_ptr<content::BrowserMainParts> main_parts =
      ChromeContentBrowserClient::CreateBrowserMainParts(is_integration_test);
  ChromeBrowserMainParts* chrome_main_parts =
      static_cast<ChromeBrowserMainParts*>(main_parts.get());
  chrome_main_parts->AddParts(std::make_unique<CruxBrowserMainExtraParts>());
#if BUILDFLAG(ENABLE_OMAHA4)
  chrome_main_parts->AddParts(
      std::make_unique<CruxBrowserMainExtraPartsP3A>());
#endif
  return main_parts;
}

bool CruxContentBrowserClient::AreIsolatedWebAppsEnabled(
    content::BrowserContext* browser_context) {
  return false;
}

void CruxContentBrowserClient::BrowserURLHandlerCreated(
    content::BrowserURLHandler* handler) {
  handler->AddHandlerPair(&HandleURLOverrideRewrite, &HandleURLOverrideRewrite);
  ChromeContentBrowserClient::BrowserURLHandlerCreated(handler);
}

void CruxContentBrowserClient::RenderProcessWillLaunch(
    content::RenderProcessHost* host) {
  Profile* profile = Profile::FromBrowserContext(host->GetBrowserContext());
  // The CruxRendererUpdater might be null for some irregular profiles, e.g.
  // the System Profile.
  if (CruxRendererUpdater* service =
          CruxRendererUpdaterFactory::GetForProfile(profile)) {
    service->InitializeRenderer(host);
  }

  ChromeContentBrowserClient::RenderProcessWillLaunch(host);
}

void CruxContentBrowserClient::
    RegisterAssociatedInterfaceBindersForRenderFrameHost(
        content::RenderFrameHost& render_frame_host,                // NOLINT
        blink::AssociatedInterfaceRegistry& associated_registry) {  // NOLINT
#if BUILDFLAG(ENABLE_WIDEVINE)
  associated_registry.AddInterface<
      crux_drm::mojom::CruxDRM>(base::BindRepeating(
      [](content::RenderFrameHost* render_frame_host,
         mojo::PendingAssociatedReceiver<crux_drm::mojom::CruxDRM> receiver) {
        CruxDrmTabHelper::BindCruxDRM(std::move(receiver), render_frame_host);
      },
      &render_frame_host));
#endif  // BUILDFLAG(ENABLE_WIDEVINE)

#if !BUILDFLAG(IS_ANDROID)
  associated_registry.AddInterface<
      geolocation::mojom::CruxGeolocationPermission>(base::BindRepeating(
      [](content::RenderFrameHost* render_frame_host,
         mojo::PendingAssociatedReceiver<
             geolocation::mojom::CruxGeolocationPermission> receiver) {
        CruxGeolocationPermissionTabHelper::BindCruxGeolocationPermission(
            std::move(receiver), render_frame_host);
      },
      &render_frame_host));
#endif  // !BUILDFLAG(IS_ANDROID)

  associated_registry.AddInterface<
      crux_shields::mojom::CruxShieldsHost>(base::BindRepeating(
      [](content::RenderFrameHost* render_frame_host,
         mojo::PendingAssociatedReceiver<crux_shields::mojom::CruxShieldsHost>
             receiver) {
        crux_shields::CruxShieldsWebContentsObserver::BindCruxShieldsHost(
            std::move(receiver), render_frame_host);
      },
      &render_frame_host));

#if BUILDFLAG(ENABLE_SPEEDREADER)
  associated_registry.AddInterface<speedreader::mojom::SpeedreaderHost>(
      base::BindRepeating(
          [](content::RenderFrameHost* render_frame_host,
             mojo::PendingAssociatedReceiver<
                 speedreader::mojom::SpeedreaderHost> receiver) {
            speedreader::SpeedreaderTabHelper::BindSpeedreaderHost(
                std::move(receiver), render_frame_host);
          },
          &render_frame_host));
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
  associated_registry.AddInterface<playlist::mojom::PlaylistMediaResponder>(
      base::BindRepeating(
          &playlist::PlaylistMediaHandler::BindMediaResponderReceiver,
          &render_frame_host));
#endif  // BUILDFLAG(ENABLE_PLAYLIST)

  associated_registry.AddInterface<
      cosmetic_filters::mojom::CosmeticFiltersHandler>(base::BindRepeating(
      &cosmetic_filters::CosmeticFiltersTabHelper::BindCosmeticFiltersHandler,
      &render_frame_host));

#if BUILDFLAG(ENABLE_PSST)
  // Only the PSST isolated world ever asks for this, and entries are dropped
  // when the profile has no log service (off-the-record).
  if (base::FeatureList::IsEnabled(psst::features::kEnablePsst)) {
    associated_registry.AddInterface<psst::mojom::PsstLogSink>(
        base::BindRepeating(&psst::PsstLogReceiver::BindPsstLogSink,
                            &render_frame_host));
  }
#endif  // BUILDFLAG(ENABLE_PSST)

  ChromeContentBrowserClient::
      RegisterAssociatedInterfaceBindersForRenderFrameHost(render_frame_host,
                                                           associated_registry);
}

void CruxContentBrowserClient::RegisterTrustedWebUIInterfaceBrokers(
    content::WebUIBrowserInterfaceBrokerRegistry& registry) {
  ChromeContentBrowserClient::RegisterTrustedWebUIInterfaceBrokers(registry);
  registry.AddGlobal<color_change_listener::mojom::PageHandler>(
      base::BindRepeating(&MaybeBindColorChangeHandler));

  // CruxSettingsUI interfaces
#if BUILDFLAG(ENABLE_CONTAINERS)
  if (base::FeatureList::IsEnabled(containers::features::kContainers)) {
    registry.ForWebUI<CruxSettingsUI>()
        .Add<containers::mojom::ContainersSettingsHandler>();
  }
#endif  // BUILDFLAG(ENABLE_CONTAINERS)
#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
  if (base::FeatureList::IsEnabled(
          traffic_control::features::kTrafficControl)) {
    registry.ForWebUI<CruxSettingsUI>()
        .Add<traffic_control::mojom::TrafficControlSettingsHandler>();
  }
#endif  // BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
#if !BUILDFLAG(IS_ANDROID)
#if BUILDFLAG(ENABLE_AI_CHAT)
  registry.ForWebUI<CruxSettingsUI>()
      .Add<ai_chat::mojom::AIChatSettingsHelper>()
      .Add<ai_chat::mojom::CustomizationSettingsHandler>()
      .Add<ai_chat::mojom::OllamaService>();
#endif  // BUILDFLAG(ENABLE_AI_CHAT)
  if (base::FeatureList::IsEnabled(commands::features::kCruxCommands)) {
    registry.ForWebUI<CruxSettingsUI>()
        .Add<commands::mojom::CommandsService>();
  }
#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  if (email_aliases::features::IsEmailAliasesEnabled()) {
    registry.ForWebUI<CruxSettingsUI>()
        .Add<email_aliases::mojom::EmailAliasesService>()
        .Add<email_aliases::mojom::EmailAliasesMetrics>();
  }
#endif
  if (crux_account::features::IsCruxAccountEnabled()) {
    registry.ForWebUI<CruxSettingsUI>()
        .Add<crux_account::mojom::Authentication>()
        .Add<crux_account::mojom::DialogOpener>();
  }
  registry.ForWebUI<CruxSettingsUI>()
      .Add<crux_origin::mojom::CruxOriginSettingsHandler>();
#endif  // !BUILDFLAG(IS_ANDROID)
  // End of CruxSettingsUI interfaces

#if BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
  registry.ForWebUI<CruxOriginStartupUI>()
      .Add<crux_origin::mojom::CruxOriginStartupHandler>();
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (ai_chat::features::IsAIChatEnabled()) {
    registry.ForWebUI<AIChatUI>()
        .Add<ai_chat::mojom::AIChatUIHandler>()
        .Add<ai_chat::mojom::Service>()
        .Add<ai_chat::mojom::TabTrackerService>()
        .Add<ai_chat::mojom::BookmarksPageHandler>()
        .Add<ai_chat::mojom::HistoryUIHandler>();
    registry.ForWebUI<AIChatUntrustedConversationUI>()
        .Add<ai_chat::mojom::UntrustedUIHandler>()
        .Add<ai_chat::mojom::UntrustedService>();
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
  registry.ForWebUI<AdsInternalsUI>().Add<bat_ads::mojom::AdsInternals>();
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  registry.ForWebUI<AdsInternalsUI>().Add<bat_ads::mojom::AdsInternalsLogs>();
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

  if (base::FeatureList::IsEnabled(skus::features::kSkusFeature)) {
    registry.ForWebUI<SkusInternalsUI>().Add<skus::mojom::SkusInternals>();
  }

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  registry.ForWebUI<crux_rewards::RewardsPageUI>()
      .Add<crux_rewards::mojom::RewardsPageHandler>();
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  registry.ForWebUI<crux_wallet::WalletPageUI>()
      .Add<crux_wallet::mojom::PageHandlerFactory>()
#if !BUILDFLAG(IS_ANDROID)
      .Add<crux_wallet::mojom::LedgerBridgeService>()
#endif  // !BUILDFLAG(IS_ANDROID)
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
      .Add<crux_rewards::mojom::RewardsPageHandler>()
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
      ;
#if BUILDFLAG(ENABLE_SNAP)
  if (crux_wallet::IsSnapFeatureEnabled()) {
    registry.ForWebUI<crux_wallet::SnapsContainerUI>()
        .Add<crux_wallet::mojom::SnapService>();
  }
#endif  // BUILDFLAG(ENABLE_SNAP)
#if !BUILDFLAG(IS_ANDROID)
  registry.ForWebUI<WalletPanelUI>()
      .Add<crux_wallet::mojom::PanelHandlerFactory>()
      .Add<crux_wallet::mojom::LedgerBridgeService>()
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
      .Add<crux_rewards::mojom::RewardsPageHandler>()
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
      ;
#endif  // !BUILDFLAG(IS_ANDROID)
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

#if !BUILDFLAG(IS_ANDROID)
  auto ntp_refresh_registration =
      registry.ForWebUI<CruxNewTabPageUI>()
          .Add<crux_new_tab_page_refresh::mojom::NewTabPageHandler>()
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
          .Add<crux_rewards::mojom::RewardsPageHandler>()
#endif
#if BUILDFLAG(ENABLE_CRUX_NEWS)
          .Add<crux_news::mojom::CruxNewsController>()
#endif
          .Add<ntp_background_images::mojom::SponsoredContentAdEventHandler>();

  auto ntp_registration =
      registry.ForWebUI<CruxNewTabUI>()
          .Add<crux_new_tab_page::mojom::PageHandlerFactory>()
#if BUILDFLAG(ENABLE_CRUX_NEWS)
          .Add<crux_news::mojom::CruxNewsController>()
#endif
      ;

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (ai_chat::features::IsAIChatEnabled() &&
      ai_chat::features::IsShowAIChatInputOnNewTabPageEnabled(
          g_browser_process->local_state(),
          crux_stats::IsFirstRun(g_browser_process->local_state()))) {
    ntp_refresh_registration.Add<ai_chat::mojom::AIChatUIHandler>()
        .Add<ai_chat::mojom::Service>()
        .Add<ai_chat::mojom::TabTrackerService>()
        .Add<ai_chat::mojom::BookmarksPageHandler>()
        .Add<ai_chat::mojom::HistoryUIHandler>();
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
  if (crux_vpn::IsCruxVPNFeatureEnabled()) {
    ntp_refresh_registration.Add<crux_vpn::mojom::ServiceHandler>();
    ntp_registration.Add<crux_vpn::mojom::ServiceHandler>();
  }
#endif

  if (base::FeatureList::IsEnabled(features::kCruxNtpSearchWidget)) {
    ntp_refresh_registration.Add<searchbox::mojom::PageHandlerFactory>();
    ntp_registration.Add<searchbox::mojom::PageHandlerFactory>();
  }

  registry.ForWebUI<CruxWelcomePageUI>()
      .Add<crux_welcome_page::mojom::WelcomePageHandler>()
      .Add<theme_color_picker::mojom::ThemeColorPickerHandlerFactory>();

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  if (base::FeatureList::IsEnabled(
          crux_news::features::kCruxNewsFeedUpdate)) {
    registry.ForWebUI<CruxNewsInternalsUI>()
        .Add<crux_news::mojom::CruxNewsController>()
        .Add<crux_news::mojom::CruxNewsInternals>();
  }
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)

  if (crux_account::features::IsCruxAccountEnabled()) {
    registry.ForWebUI<CruxAccountUIDesktop>()
        .Add<crux_account::mojom::Authentication>()
        .Add<crux_account::mojom::DialogController>()
        .Add<password_strength_meter::mojom::PasswordStrengthMeter>();
  }

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  if (email_aliases::features::IsEmailAliasesEnabled()) {
    registry.ForWebUI<EmailAliasesPanelUI>()
        .Add<crux_account::mojom::Authentication>()
        .Add<email_aliases::mojom::EmailAliasesPanelHandler>()
        .Add<email_aliases::mojom::EmailAliasesService>();
    registry.ForWebUI<EmailAliasesPromoUI>()
        .Add<email_aliases::mojom::EmailAliasesPromoHandler>();
  }
#endif

#else   // !BUILDFLAG(IS_ANDROID)
  registry.ForWebUI<NewTabTakeoverUI>()
      .Add<new_tab_takeover::mojom::NewTabTakeover>();

  if (crux_account::features::IsCruxAccountEnabled()) {
    registry.ForWebUI<CruxAccountUIAndroid>()
        .Add<crux_account::mojom::Authentication>()
        .Add<crux_account::mojom::DialogOpener>()
        .Add<crux_account::mojom::DialogController>()
        .Add<password_strength_meter::mojom::PasswordStrengthMeter>();
  }
#endif  // !BUILDFLAG(IS_ANDROID)

#if BUILDFLAG(ENABLE_PSST)
  registry.ForWebUI<psst::CruxPsstDialogUI>()
      .Add<psst::mojom::PsstConsentFactory>();
#endif
}

void CruxContentBrowserClient::RegisterUntrustedWebUIInterfaceBrokers(
    content::WebUIBrowserInterfaceBrokerRegistry& registry) {
  ChromeContentBrowserClient::RegisterUntrustedWebUIInterfaceBrokers(registry);
  // Upstream's per-document ColorChangeHandler DCHECKs on a second bind, which
  // happens when leo.bundle.js and a bundled WebUI each create a BrowserProxy.
  registry.AddGlobal<color_change_listener::mojom::PageHandler>(
      base::BindRepeating(&MaybeBindColorChangeHandler));

#if BUILDFLAG(ENABLE_CRUX_VPN) && !BUILDFLAG(IS_ANDROID)
  if (crux_vpn::IsCruxVPNFeatureEnabled()) {
    registry.ForWebUI<VPNPanelUI>()
        .Add<crux_vpn::mojom::PanelHandlerFactory>();
  }
#endif

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
  if (base::FeatureList::IsEnabled(playlist::features::kPlaylist)) {
    registry.ForWebUI<playlist::PlaylistUI>()
        .Add<playlist::mojom::PageHandlerFactory>();
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS) && !BUILDFLAG(IS_ANDROID)
  if (base::FeatureList::IsEnabled(crux_news::features::kCruxNewsSidebar)) {
    registry.ForWebUI<CruxNewsUI>()
        .Add<crux_news::mojom::CruxNewsController>();
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET) && !BUILDFLAG(IS_ANDROID)
  if (crux_wallet::IsMojoForLedgerEnabled()) {
    registry.ForWebUI<ledger::UntrustedLedgerUI>()
        .Add<crux_wallet::mojom::LedgerBridgeUIHandler>();
  }
  registry.ForWebUI<polkadot::UntrustedPolkadotUI>()
      .Add<crux_wallet::mojom::PolkadotBridgeUIHandler>();
#endif
}

std::optional<base::UnguessableToken>
CruxContentBrowserClient::GetEphemeralStorageToken(
    content::RenderFrameHost* render_frame_host,
    const url::Origin& origin) {
  DCHECK(render_frame_host);
  auto* wc = content::WebContents::FromRenderFrameHost(render_frame_host);
  if (!wc) {
    return std::nullopt;
  }

  auto* es_tab_helper =
      ephemeral_storage::EphemeralStorageTabHelper::FromWebContents(wc);
  if (!es_tab_helper) {
    return std::nullopt;
  }

  return es_tab_helper->GetEphemeralStorageToken(origin);
}

crux_shields::mojom::ShieldsSettingsPtr
CruxContentBrowserClient::WorkerGetCruxShieldSettings(
    const GURL& url,
    content::BrowserContext* browser_context,
    const content::StoragePartitionConfig* storage_partition_config) {
  const crux_shields::mojom::FarblingLevel farbling_level =
      crux_shields::GetFarblingLevel(
          HostContentSettingsMapFactory::GetForProfile(browser_context), url);
  std::string additional_entropy;
#if BUILDFLAG(ENABLE_CONTAINERS)
  if (storage_partition_config &&
      base::FeatureList::IsEnabled(containers::features::kContainers)) {
    additional_entropy =
        std::string(containers::GetContainerIdFromStoragePartitionConfig(
            *storage_partition_config));
  }
#endif
  auto* shields_settings_service =
      CruxShieldsSettingsServiceFactory::GetForProfile(
          Profile::FromBrowserContext(browser_context));
  const base::Token farbling_token =
      farbling_level != crux_shields::mojom::FarblingLevel::OFF &&
              shields_settings_service
          ? shields_settings_service->GetFarblingToken(
                url, base::as_byte_span(additional_entropy))
          : base::Token();

  PrefService* pref_service = user_prefs::UserPrefs::Get(browser_context);

  return crux_shields::mojom::ShieldsSettings::New(
      farbling_level, farbling_token, std::vector<std::string>(),
      crux_shields::IsReduceLanguageEnabledForProfile(pref_service),
      IsJsBlockingEnforced(browser_context, url),
      crux_user_agent::ShouldHideCruxBrand(url));
}

#if BUILDFLAG(ENABLE_LOCAL_AI)
mojo::PendingRemote<local_ai::mojom::AsrSession>
CruxContentBrowserClient::GetAsrSession() {
  return speech::OnDeviceSpeechRecognitionController::Get()->GetAsrSession();
}
#endif

std::unique_ptr<optimization_guide::ModelBrokerClient>
CruxContentBrowserClient::CreateModelBrokerClient(content::BrowserContext*) {
  // Crux does not use optimization guide models.
  return nullptr;
}

bool CruxContentBrowserClient::CanCreateWindow(
    content::RenderFrameHost* opener,
    const GURL& opener_url,
    const GURL& opener_top_level_frame_url,
    const url::Origin& source_origin,
    content::mojom::WindowContainerType container_type,
    const GURL& target_url,
    const content::Referrer& referrer,
    const std::string& frame_name,
    ui::mojom::WindowOpenDisposition disposition,
    const blink::mojom::WindowFeatures& features,
    bool user_gesture,
    bool opener_suppressed,
    bool* no_javascript_access) {
  // Check base implementation first
  bool can_create_window = ChromeContentBrowserClient::CanCreateWindow(
      opener, opener_url, opener_top_level_frame_url, source_origin,
      container_type, target_url, referrer, frame_name, disposition, features,
      user_gesture, opener_suppressed, no_javascript_access);

#if BUILDFLAG(ENABLE_REQUEST_OTR)
  // If the user has requested going off-the-record in this tab, don't allow
  // opening new windows via script
  if (content::WebContents* web_contents =
          content::WebContents::FromRenderFrameHost(opener)) {
    if (request_otr::
            RequestOTRStorageTabHelper* request_otr_storage_tab_helper =
                request_otr::RequestOTRStorageTabHelper::FromWebContents(
                    web_contents)) {
      if (request_otr_storage_tab_helper->has_requested_otr()) {
        *no_javascript_access = true;
      }
    }
  }
#endif

  return can_create_window && google_sign_in_permission::CanCreateWindow(
                                  opener, opener_url, target_url);
}

void CruxContentBrowserClient::
    RegisterAssociatedInterfaceBindersForServiceWorker(
        const content::ServiceWorkerVersionBaseInfo&
            service_worker_version_info,
        blink::AssociatedInterfaceRegistry& associated_registry) {
  ChromeContentBrowserClient::
      RegisterAssociatedInterfaceBindersForServiceWorker(
          service_worker_version_info, associated_registry);
  if (crux_search::IsAllowedHost(service_worker_version_info.scope)) {
    associated_registry.AddInterface<crux_search::mojom::CruxSearchFallback>(
        base::BindRepeating(&BindCruxSearchFallbackHost,
                            service_worker_version_info.process_id));
  }
}

void CruxContentBrowserClient::RegisterBrowserInterfaceBindersForFrame(
    content::RenderFrameHost* render_frame_host,
    mojo::BinderMapWithContext<content::RenderFrameHost*>* map) {
  ChromeContentBrowserClient::RegisterBrowserInterfaceBindersForFrame(
      render_frame_host, map);
  map->Add<cosmetic_filters::mojom::CosmeticFiltersResources>(
      base::BindRepeating(&BindCosmeticFiltersResources));
  map->Add<misc_metrics::mojom::Web3Metrics>(
      base::BindRepeating(&BindWeb3Metrics));
  if (crux_search::IsDefaultAPIEnabled()) {
    map->Add<crux_search::mojom::CruxSearchDefault>(
        base::BindRepeating(&BindCruxSearchDefaultHost));
  }

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  if (crux_wallet::IsAllowedForContext(
          render_frame_host->GetBrowserContext())) {
    map->Add<crux_wallet::mojom::EthereumProvider>(base::BindRepeating(
        &crux_wallet::CruxWalletTabHelper::BindEthereumProvider));
    map->Add<crux_wallet::mojom::SolanaProvider>(base::BindRepeating(
        &crux_wallet::CruxWalletTabHelper::BindSolanaProvider));
    if (crux_wallet::IsCardanoDAppSupportEnabled()) {
      map->Add<crux_wallet::mojom::CardanoProvider>(base::BindRepeating(
          &crux_wallet::CruxWalletTabHelper::BindCardanoProvider));
    }
    if (crux_wallet::IsPolkadotDAppSupportEnabled()) {
      map->Add<crux_wallet::mojom::PolkadotProvider>(base::BindRepeating(
          &crux_wallet::CruxWalletTabHelper::BindPolkadotProvider));
    }
  }
#endif

  map->Add<skus::mojom::SkusService>(
      base::BindRepeating(&MaybeBindSkusSdkImpl));
#if BUILDFLAG(ENABLE_LOCAL_AI)
  if (base::FeatureList::IsEnabled(local_ai::kCruxOnDeviceSpeechRecognition)) {
    content::RegisterWebUIControllerInterfaceBinder<
        local_ai::mojom::SpeechRecognitionFactoryHost,
        local_ai::UntrustedOnDeviceSpeechRecognitionWorkerUI>(map);
  }
  map->Add<history_embeddings::mojom::PageHandlerFactory>(base::BindRepeating(
      &history_embeddings::HistoryEmbeddingsPageHandlerFactory::BindForFrame));
#endif
#if BUILDFLAG(ENABLE_CRUX_VPN)
  map->Add<crux_vpn::mojom::ServiceHandler>(
      base::BindRepeating(&MaybeBindCruxVpnImpl));
#endif

#if !BUILDFLAG(IS_ANDROID)
  content::RegisterWebUIControllerInterfaceBinder<
      crux_private_new_tab::mojom::PageHandler, CruxPrivateNewTabUI>(map);
  content::RegisterWebUIControllerInterfaceBinder<
      crux_shields::mojom::PanelHandlerFactory, ShieldsPanelUI>(map);
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  content::RegisterWebUIControllerInterfaceBinder<
      crux_rewards::mojom::RewardsPageHandler,
      crux_rewards::RewardsPageTopUI>(map);
#endif
#endif  // !BUILDFLAG(IS_ANDROID)

  map->Add<color_change_listener::mojom::PageHandler>(
      base::BindRepeating(&MaybeBindColorChangeHandler));

#if BUILDFLAG(ENABLE_AI_CHAT)
  auto* prefs =
      user_prefs::UserPrefs::Get(render_frame_host->GetBrowserContext());
  if (ai_chat::IsAIChatEnabled(prefs) &&
      Profile::FromBrowserContext(render_frame_host->GetBrowserContext())
          ->IsRegularProfile()) {
    // WebUI -> Browser interface
    content::RegisterWebUIControllerInterfaceBinder<
        ai_chat::mojom::AIChatUIHandler, AIChatUI>(map);
  }
#if BUILDFLAG(IS_ANDROID)
  if (ai_chat::IsAIChatEnabled(prefs)) {
    map->Add<ai_chat::mojom::IAPSubscription>(
        base::BindRepeating(&BindIAPSubscription));
  }
#endif
#endif

#if BUILDFLAG(IS_ANDROID)
  if (base::FeatureList::IsEnabled(crux_origin::features::kCruxOrigin)) {
    map->Add<crux_origin::mojom::OriginIAPSubscription>(
        base::BindRepeating(&BindOriginIAPSubscription));
  }
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER) && !BUILDFLAG(IS_ANDROID)
  content::RegisterWebUIControllerInterfaceBinder<
      speedreader::mojom::ToolbarFactory, SpeedreaderToolbarUI>(map);
#endif

#if BUILDFLAG(ENABLE_CRUX_EDUCATION)
  content::RegisterWebUIControllerInterfaceBinder<
      crux_education::mojom::PageHandlerFactory, CruxEducationPageUI>(map);
  content::RegisterWebUIControllerInterfaceBinder<
      crux_browser_command::mojom::CruxBrowserCommandHandlerFactory,
      CruxEducationPageUI>(map);
#endif
}

bool CruxContentBrowserClient::HandleExternalProtocol(
    const GURL& url,
    content::WebContents::Getter web_contents_getter,
    content::FrameTreeNodeId frame_tree_node_id,
    content::NavigationUIData* navigation_data,
    bool is_primary_main_frame,
    bool is_in_fenced_frame_tree,
    network::mojom::WebSandboxFlags sandbox_flags,
    ui::PageTransition page_transition,
    bool has_user_gesture,
    const std::optional<url::Origin>& initiating_origin,
    content::RenderFrameHost* initiator_document,
    const net::IsolationInfo& isolation_info,
    mojo::PendingRemote<network::mojom::URLLoaderFactory>* out_factory) {
  return ChromeContentBrowserClient::HandleExternalProtocol(
      url, web_contents_getter, frame_tree_node_id, navigation_data,
      is_primary_main_frame, is_in_fenced_frame_tree, sandbox_flags,
      page_transition, has_user_gesture, initiating_origin, initiator_document,
      isolation_info, out_factory);
}

void CruxContentBrowserClient::AppendExtraCommandLineSwitches(
    base::CommandLine* command_line,
    int child_process_id) {
  ChromeContentBrowserClient::AppendExtraCommandLineSwitches(command_line,
                                                             child_process_id);

  std::string process_type =
      command_line->GetSwitchValueASCII(switches::kProcessType);
  if (process_type == switches::kRendererProcess) {
#if BUILDFLAG(CRUX_V8_ENABLE_DRUMBRAKE)
    if (base::FeatureList::IsEnabled(features::kCruxWebAssemblyJitless)) {
      content::RenderProcessHost* process =
          content::RenderProcessHost::FromID(child_process_id);
      if (process && process->IsJitDisabled()) {
        command_line->AppendSwitchASCII(blink::switches::kJavaScriptFlags,
                                        "--wasm-jitless");
      }
    }
#endif  // BUILDFLAG(CRUX_V8_ENABLE_DRUMBRAKE)
    // Command line parameters from the browser process are propagated to the
    // renderers *after* ContentBrowserClient::AppendExtraCommandLineSwitches()
    // is called from RenderProcessHostImpl::AppendRendererCommandLine(). This
    // means we have to inspect the main browser process' parameters for the
    // |switches::kTestType| as it will be too soon to find it on command_line.
    const base::CommandLine& browser_command_line =
        *base::CommandLine::ForCurrentProcess();
    if (!browser_command_line.HasSwitch(switches::kTestType)) {
      if (command_line->HasSwitch(switches::kEnableIsolatedWebAppsInRenderer)) {
        command_line->RemoveSwitch(switches::kEnableIsolatedWebAppsInRenderer);
      }
    }

    // Switches to pass to render processes.
    static const char* const kSwitchNames[] = {
        translate::switches::kCruxTranslateUseGoogleEndpoint,
    };
    command_line->CopySwitchesFrom(browser_command_line, kSwitchNames);
  }
}

std::vector<std::unique_ptr<blink::URLLoaderThrottle>>
CruxContentBrowserClient::CreateURLLoaderThrottles(
    const network::ResourceRequest& request,
    content::BrowserContext* browser_context,
    const content::WebContents::Getter& wc_getter,
    content::NavigationUIData* navigation_ui_data,
    content::FrameTreeNodeId frame_tree_node_id,
    std::optional<int64_t> navigation_id) {
  auto result = ChromeContentBrowserClient::CreateURLLoaderThrottles(
      request, browser_context, wc_getter, navigation_ui_data,
      frame_tree_node_id, navigation_id);

  // Intercept navigations only. We don't yet have a renderer side throttler for
  // the same, which would encompass a wider array for n/w requests like
  // sub-resources, fetch etc. Currently, those requests are handled via
  // crux_site_hacks_network_delegate_helper.
  // TODO(https://github.com/brave/brave-browser/issues/61817): Add a renderer
  // side throttler.
  Profile* profile = Profile::FromBrowserContext(browser_context);
  if (auto query_filter_throttle =
          query_filter::QueryFilterThrottle::MaybeCreateThrottle(
              CruxShieldsSettingsServiceFactory::GetForProfile(profile),
              request)) {
    result.push_back(std::move(query_filter_throttle));
  }

#if BUILDFLAG(ENABLE_LOCAL_AI)
  // Not in the `contents` check: worker scripts load with no WebContents.
  if (auto throttle = local_ai::NoNetworkConnectionAllowlistThrottle::
          MaybeCreateThrottleFor(request.url)) {
    result.push_back(std::move(throttle));
  }
#endif  // BUILDFLAG(ENABLE_LOCAL_AI)

  content::WebContents* contents = wc_getter.Run();

  if (contents) {
    const bool isMainFrame =
        request.resource_type ==
        static_cast<int>(blink::mojom::ResourceType::kMainFrame);

    auto body_sniffer_throttle =
        std::make_unique<body_sniffer::BodySnifferThrottle>(
            base::SingleThreadTaskRunner::GetCurrentDefault());

    // Speedreader
#if BUILDFLAG(ENABLE_SPEEDREADER)
    auto* tab_helper = speedreader::SpeedreaderTabHelper::From(
        tabs::TabInterface::MaybeGetFromContents(contents));
    if (tab_helper && isMainFrame) {
      auto* speedreader_service =
          speedreader::SpeedreaderServiceFactory::GetForBrowserContext(
              browser_context);
      CHECK(speedreader_service);

      auto producer =
          speedreader::SpeedreaderDistilledPageProducer::MaybeCreate(
              request.url, tab_helper->GetWeakPtr());
      if (producer) {
        body_sniffer_throttle->SetBodyProducer(std::move(producer));
      }

      auto handler = speedreader::SpeedreaderBodyDistiller::MaybeCreate(
          g_crux_browser_process->speedreader_rewriter_service(),
          speedreader_service, tab_helper->GetWeakPtr());
      if (handler) {
        body_sniffer_throttle->AddHandler(std::move(handler));
      }
    }
#endif  // ENABLE_SPEEDREADER

    if (isMainFrame) {
      // De-AMP
      auto handler = de_amp::DeAmpBodyHandler::Create(request, wc_getter);
      if (handler) {
        body_sniffer_throttle->AddHandler(std::move(handler));
      }
    }

    result.push_back(std::move(body_sniffer_throttle));

    if (auto google_sign_in_permission_throttle =
            google_sign_in_permission::GoogleSignInPermissionThrottle::
                MaybeCreateThrottleFor(request, wc_getter)) {
      result.push_back(std::move(google_sign_in_permission_throttle));
    }
  }

  return result;
}

std::vector<std::unique_ptr<blink::URLLoaderThrottle>>
CruxContentBrowserClient::CreateURLLoaderThrottlesForKeepAlive(
    content::BrowserContext* browser_context,
    content::FrameTreeNodeId frame_tree_node_id) {
  auto result =
      ChromeContentBrowserClient::CreateURLLoaderThrottlesForKeepAlive(
          browser_context, frame_tree_node_id);
#if BUILDFLAG(ENABLE_TOR)
  // Keepalive requests, e.g. fetchLater(), can be sent or redirected after
  // the initiating renderer is gone, so renderer-side throttles do not cover
  // them.
  if (auto onion_domain_throttle =
          tor::OnionDomainThrottle::MaybeCreateThrottleForKeepAlive(
              IsOnionAllowed(browser_context))) {
    result.push_back(std::move(onion_domain_throttle));
  }
#endif  // BUILDFLAG(ENABLE_TOR)
  return result;
}

void CruxContentBrowserClient::WillCreateURLLoaderFactory(
    content::BrowserContext* browser_context,
    content::RenderFrameHost* frame,
    int render_process_id,
    URLLoaderFactoryType type,
    const url::Origin& request_initiator,
    const net::IsolationInfo& isolation_info,
    std::optional<int64_t> navigation_id,
    ukm::SourceIdObj ukm_source_id,
    network::URLLoaderFactoryBuilder& factory_builder,
    mojo::PendingRemote<network::mojom::TrustedURLLoaderHeaderClient>*
        header_client,
    bool* bypass_redirect_checks,
    bool* disable_secure_dns,
    network::mojom::URLLoaderFactoryOverridePtr* factory_override,
    scoped_refptr<base::SequencedTaskRunner> navigation_response_task_runner,
    bool is_for_network_service) {
  // TODO(iefremov): Skip proxying for certain requests?
  base::OnceCallback<void(bool)> set_bypass_redirect_checks;
  if (base::FeatureList::IsEnabled(features::kCruxRequestInfoUniquePtr)) {
    if (auto* proxy =
            CruxProxyingURLLoaderFactory<base::WeakPtr>::MaybeProxyRequest(
                browser_context, frame, factory_builder, type,
                request_initiator, isolation_info, navigation_id,
                navigation_response_task_runner)) {
      set_bypass_redirect_checks =
          base::BindOnce(&CruxProxyingURLLoaderFactory<
                             base::WeakPtr>::set_bypass_redirect_checks,
                         base::Unretained(proxy));
    }
  } else {
    // Ignore shared_ptr presubmit error, this is old code we are trying to
    // convert to unique_ptr/WeakPtr
    if (auto* proxy = CruxProxyingURLLoaderFactory<
            std::shared_ptr>::MaybeProxyRequest(  // nocheck
            browser_context, frame, factory_builder, type, request_initiator,
            isolation_info, navigation_id, navigation_response_task_runner)) {
      set_bypass_redirect_checks = base::BindOnce(
          &CruxProxyingURLLoaderFactory<
              std::shared_ptr>::set_bypass_redirect_checks,  // nocheck
          base::Unretained(proxy));
    }
  }

  ChromeContentBrowserClient::WillCreateURLLoaderFactory(
      browser_context, frame, render_process_id, type, request_initiator,
      isolation_info, std::move(navigation_id), ukm_source_id, factory_builder,
      header_client, bypass_redirect_checks, disable_secure_dns,
      factory_override, navigation_response_task_runner,
      is_for_network_service);

  // Crux's proxy sits outside upstream ones, so it must honor their
  // authorization of otherwise-unsafe redirects, as downstream loaders do.
  if (set_bypass_redirect_checks && bypass_redirect_checks) {
    std::move(set_bypass_redirect_checks).Run(*bypass_redirect_checks);
  }
}

content::ContentBrowserClient::WebSocketOptions
CruxContentBrowserClient::GetWebSocketOptions(
    content::RenderFrameHost* frame) {
  auto options = ChromeContentBrowserClient::GetWebSocketOptions(frame);
#if BUILDFLAG(ENABLE_TOR)
  // Only .onion pages need their Origin rewritten. Shared and service workers
  // have no frame, so their origin is not known here and they always get the
  // client.
  if (!frame || net::IsOnion(frame->GetLastCommittedOrigin())) {
    mojo::PendingRemote<network::mojom::TrustedHeaderClient> header_client;
    crux::OnionOriginHeaderClient::Create(
        header_client.InitWithNewPipeAndPassReceiver(),
        std::move(options.header_client));
    options.header_client = std::move(header_client);
  }
#endif  // BUILDFLAG(ENABLE_TOR)
  return options;
}

// Intercept frame and worker handshakes so they go through Crux's network
// request handling (e.g. ad blocking). Shared and service workers have no
// RenderFrameHost; see crbug.com/40195467.
bool CruxContentBrowserClient::WillInterceptWebSocket(
    content::RenderFrameHost*) {
  return base::FeatureList::IsEnabled(
      features::kCruxEnableShieldsForWebSocketsFromWorkers);
}

void CruxContentBrowserClient::WillCreateWebTransport(
    int process_id,
    int frame_routing_id,
    const GURL& url,
    const url::Origin& initiator_origin,
    mojo::PendingRemote<network::mojom::WebTransportHandshakeClient>
        handshake_client,
    WillCreateWebTransportCallback callback) {
  if (auto* render_process_host =
          content::RenderProcessHost::FromID(process_id)) {
    if (ShouldBlockOnionRequest(render_process_host->GetBrowserContext(),
                                url)) {
      auto error = network::mojom::WebTransportError::New();
      error->net_error = net::ERR_NAME_NOT_RESOLVED;
      std::move(callback).Run(std::move(handshake_client), std::move(error));
      return;
    }
  }

  ChromeContentBrowserClient::WillCreateWebTransport(
      process_id, frame_routing_id, url, initiator_origin,
      std::move(handshake_client), std::move(callback));
}

void CruxContentBrowserClient::ConfigureNetworkContextParams(
    content::BrowserContext* context,
    bool in_memory,
    const base::FilePath& relative_partition_path,
    network::mojom::NetworkContextParams* network_context_params,
    cert_verifier::mojom::CertVerifierCreationParams*
        cert_verifier_creation_params) {
  ChromeContentBrowserClient::ConfigureNetworkContextParams(
      context, in_memory, relative_partition_path, network_context_params,
      cert_verifier_creation_params);
  // .onion may only be resolved in Tor profiles, where it goes through the
  // Tor proxy.
  network_context_params->tor_mode = context->IsTor()
                                         ? network::mojom::TorMode::kEnabled
                                         : network::mojom::TorMode::kDisabled;
}

template <template <typename> class T>
void CruxContentBrowserClient::CreateChromeWebSocket(
    content::RenderFrameHost* frame,
    const GURL& url,
    const net::SiteForCookies& site_for_cookies,
    const std::optional<std::string>& user_agent,
    mojo::PendingRemote<network::mojom::WebSocketHandshakeClient>
        handshake_client,
    content::ContentBrowserClient::WebSocketOptions options,
    CruxProxyingWebSocket<T>* proxy) {
  if (ChromeContentBrowserClient::WillInterceptWebSocket(frame)) {
    ChromeContentBrowserClient::CreateWebSocket(
        frame, proxy->CreateWebSocketFactory(), url, site_for_cookies,
        user_agent, std::move(handshake_client), std::move(options));
  } else {
    proxy->Start(std::move(handshake_client), std::move(options.header_client));
  }
}
void CruxContentBrowserClient::CreateWebSocketWithFrameId(
    content::RenderFrameHost* frame,
    content::ContentBrowserClient::WebSocketFactory factory,
    const GURL& url,
    const net::SiteForCookies& site_for_cookies,
    const std::optional<std::string>& user_agent,
    mojo::PendingRemote<network::mojom::WebSocketHandshakeClient>
        handshake_client,
    content::ContentBrowserClient::WebSocketOptions options,
    int process_id,
    const url::Origin& initiator_origin) {
  content::BrowserContext* browser_context = nullptr;
  content::GlobalRenderFrameHostToken render_frame_token;
  url::Origin request_initiator;
  if (frame) {
    browser_context = frame->GetBrowserContext();
    render_frame_token = frame->GetGlobalFrameToken();
    request_initiator = frame->GetLastCommittedOrigin();
  } else {
    // Frameless SharedWorker/ServiceWorker handshake (crbug.com/40195467): use
    // the initiator renderer's process and origin instead of a RenderFrameHost.
    auto* process = content::RenderProcessHost::FromID(process_id);
    if (!process) {
      // The initiating renderer is already gone; close the handshake rather
      // than leaving the pipe hanging.
      mojo::Remote<network::mojom::WebSocketHandshakeClient> client(
          std::move(handshake_client));
      client->OnFailure(std::string(), net::ERR_FAILED, 0);
      return;
    }
    browser_context = process->GetBrowserContext();
    request_initiator = initiator_origin;
  }

  if (ShouldBlockOnionRequest(browser_context, url)) {
    mojo::Remote<network::mojom::WebSocketHandshakeClient> client(
        std::move(handshake_client));
    client->OnFailure(std::string(), net::ERR_NAME_NOT_RESOLVED, 0);
    return;
  }

  if (base::FeatureList::IsEnabled(features::kCruxRequestInfoUniquePtr)) {
    auto* proxy = CruxProxyingWebSocket<base::WeakPtr>::ProxyWebSocket(
        browser_context, render_frame_token, request_initiator,
        std::move(factory), url, site_for_cookies, user_agent);
    CreateChromeWebSocket<base::WeakPtr>(
        frame, url, site_for_cookies, user_agent, std::move(handshake_client),
        std::move(options), proxy);
  } else {
    // Ignore shared_ptr presubmit error, this is old code we are trying to
    // convert to unique_ptr/WeakPtr
    auto* proxy =
        CruxProxyingWebSocket<std::shared_ptr>::ProxyWebSocket(  // nocheck
            browser_context, render_frame_token, request_initiator,
            std::move(factory), url, site_for_cookies, user_agent);
    CreateChromeWebSocket<std::shared_ptr>(  // nocheck
        frame, url, site_for_cookies,        // nocheck
        user_agent, std::move(handshake_client), std::move(options), proxy);
  }
}

void CruxContentBrowserClient::MaybeHideReferrer(
    content::BrowserContext* browser_context,
    const GURL& request_url,
    const GURL& document_url,
    blink::mojom::ReferrerPtr* referrer) {
  DCHECK(referrer && !referrer->is_null());
#if BUILDFLAG(ENABLE_EXTENSIONS)
  if (document_url.SchemeIs(extensions::kExtensionScheme) ||
      request_url.SchemeIs(extensions::kExtensionScheme)) {
    return;
  }
#endif
  if (document_url.SchemeIs(content::kChromeUIScheme) ||
      request_url.SchemeIs(content::kChromeUIScheme)) {
    return;
  }

  Profile* profile = Profile::FromBrowserContext(browser_context);
  const bool allow_referrers = crux_shields::AreReferrersAllowed(
      HostContentSettingsMapFactory::GetForProfile(profile), document_url);
  const bool shields_up = crux_shields::IsCruxShieldsEnabled(
      HostContentSettingsMapFactory::GetForProfile(profile), document_url);

  content::Referrer new_referrer;
  if (crux_shields::MaybeChangeReferrer(allow_referrers, shields_up,
                                         (*referrer)->url, request_url,
                                         &new_referrer)) {
    (*referrer)->url = new_referrer.url;
    (*referrer)->policy = new_referrer.policy;
  }
}

bool CruxContentBrowserClient::IsHandledURL(const GURL& url) {
  // Keep the crux:// alias out of the external-protocol permission fallback.
  return url.SchemeIs(content::kCruxUIScheme) ||
         ChromeContentBrowserClient::IsHandledURL(url);
}

std::optional<GURL> CruxContentBrowserClient::GetEffectiveURL(
    content::BrowserContext* browser_context,
    const GURL& url) {
  Profile* profile = Profile::FromBrowserContext(browser_context);
  if (!profile) {
    return std::nullopt;
  }

#if BUILDFLAG(ENABLE_EXTENSIONS)
  if (extensions::ChromeContentBrowserClientExtensionsPart::
          AreExtensionsDisabledForProfile(profile)) {
    return std::nullopt;
  }
  return ChromeContentBrowserClientExtensionsPart::GetEffectiveURL(profile,
                                                                   url);
#else
  return std::nullopt;
#endif
}

// [static]
bool CruxContentBrowserClient::HandleURLOverrideRewrite(
    GURL* url,
    content::BrowserContext* browser_context) {
  // Some of these rewrites are for WebUI pages with URL that has moved.
  // After rewrite happens, GetWebUIFactoryFunction() will work as expected.
  // (see browser\ui\webui\crux_web_ui_controller_factory.cc for more info)
  //
  // Scope of schema is intentionally narrower than content::HasWebUIScheme(url)
  // which also allows both `chrome-untrusted` and `chrome-devtools`.
  if (!url->SchemeIs(content::kCruxUIScheme) &&
      !url->SchemeIs(content::kChromeUIScheme)) {
    return false;
  }

  // crux://sync => crux://settings/cruxSync
  if (url->host() == chrome::kCruxUISyncHost) {
    GURL::Replacements replacements;
    replacements.SetSchemeStr(content::kChromeUIScheme);
    replacements.SetHostStr(chrome::kChromeUISettingsHost);
    replacements.SetPathStr(kCruxSyncPath);
    *url = url->ReplaceComponents(replacements);
    return true;
  }

#if !BUILDFLAG(IS_ANDROID)
  // crux://adblock => crux://settings/shields/filters
  if (url->host() == kAdblockHost) {
    GURL::Replacements replacements;
    replacements.SetSchemeStr(content::kChromeUIScheme);
    replacements.SetHostStr(chrome::kChromeUISettingsHost);
    replacements.SetPathStr(kContentFiltersPath);
    *url = url->ReplaceComponents(replacements);
    return false;
  }
#endif

  // no special win10 welcome page
  if (url->host() == kWelcomeHost) {
    *url = GURL(kWelcomeURL);
    return true;
  }

  return false;
}

void CruxContentBrowserClient::CreateThrottlesForNavigation(
    content::NavigationThrottleRegistry& registry) {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  // inserting the navigation throttle at the fist position before any java
  // navigation happens
  crux_rewards::RewardsProtocolNavigationThrottle::MaybeCreateAndAdd(
      registry, crux_rewards::RewardsServiceFactory::GetForProfile(
                    Profile::FromBrowserContext(registry.GetNavigationHandle()
                                                    .GetWebContents()
                                                    ->GetBrowserContext())));
#endif

  ChromeContentBrowserClient::CreateThrottlesForNavigation(registry);

  content::NavigationHandle& navigation_handle = registry.GetNavigationHandle();
  content::BrowserContext* context =
      navigation_handle.GetWebContents()->GetBrowserContext();

  CruxAccountNavigationThrottle::MaybeCreateAndAdd(registry);

#if !BUILDFLAG(IS_ANDROID)
  NewTabShowsNavigationThrottle::MaybeCreateAndAdd(registry);
  SplitViewLinkNavigationThrottle::MaybeCreateAndAdd(registry);
#endif

#if BUILDFLAG(ENABLE_TOR)
  tor::TorNavigationThrottle::MaybeCreateAndAdd(registry, context->IsTor());
  tor::OnionLocationNavigationThrottle::MaybeCreateAndAdd(
      registry, TorProfileServiceFactory::IsTorDisabled(context),
      context->IsTor());
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  decentralized_dns::DecentralizedDnsNavigationThrottle::MaybeCreateAndAdd(
      registry, user_prefs::UserPrefs::Get(context),
      g_browser_process->local_state(),
      g_browser_process->GetApplicationLocale());
#endif

  // Debounce
  debounce::DebounceNavigationThrottle::MaybeCreateAndAdd(
      registry,
      debounce::DebounceServiceFactory::GetForBrowserContext(context));

#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
  if (base::FeatureList::IsEnabled(
          traffic_control::features::kTrafficControl)) {
    traffic_control::TrafficControlNavigationThrottle::MaybeCreateAndAdd(
        registry, TrafficControlServiceFactory::GetForProfile(
                      Profile::FromBrowserContext(context)));
  }
#endif

  // The HostContentSettingsMap might be null for some irregular profiles, e.g.
  // the System Profile.
  auto* host_content_settings_map =
      HostContentSettingsMapFactory::GetForProfile(context);
  if (host_content_settings_map) {
    crux_shields::DomainBlockNavigationThrottle::MaybeCreateAndAdd(
        registry, g_crux_browser_process->ad_block_service(),
        g_crux_browser_process->ad_block_service()->custom_filters_provider(),
        EphemeralStorageServiceFactory::GetForContext(context),
        host_content_settings_map, g_browser_process->GetApplicationLocale());
  }

#if BUILDFLAG(ENABLE_REQUEST_OTR)
  // Request Off-The-Record
  request_otr::RequestOTRNavigationThrottle::MaybeCreateAndAdd(
      registry,
      request_otr::RequestOTRServiceFactory::GetForBrowserContext(context),
      EphemeralStorageServiceFactory::GetForContext(context),
      Profile::FromBrowserContext(context)->GetPrefs(),
      g_browser_process->GetApplicationLocale());
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (Profile::FromBrowserContext(context)->IsRegularProfile()) {
    ai_chat::AIChatThrottle::MaybeCreateAndAdd(registry);
  }

#if !BUILDFLAG(IS_ANDROID)
  ai_chat::AIChatCruxSearchThrottle::MaybeCreateAndAdd(
      base::BindOnce(&ai_chat::OpenAIChatForTab), registry,
      ai_chat::AIChatServiceFactory::GetForBrowserContext(context),
      user_prefs::UserPrefs::Get(context));
#endif
#endif

  crux_search::BackupResultsNavigationThrottle::MaybeCreateAndAdd(registry);
}

// Updates the global privacy control web preference and returns true if it is
// changed.
bool UpdateGlobalPrivacyControlWebPreference(WebContents* web_contents,
                                             WebPreferences* prefs) {
  Profile* profile =
      Profile::FromBrowserContext(web_contents->GetBrowserContext());
  CHECK(profile);

  const bool global_privacy_control_enabled =
      global_privacy_control::IsGlobalPrivacyControlEnabled(
          profile->GetPrefs());
  if (prefs->global_privacy_control_enabled == global_privacy_control_enabled) {
    return false;
  }

  prefs->global_privacy_control_enabled = global_privacy_control_enabled;
  return true;
}

std::vector<url::Origin>
CruxContentBrowserClient::GetOriginsRequiringDedicatedProcess() {
  std::vector<url::Origin> isolated_origin_list;

  std::transform(skus::kSafeOrigins.cbegin(), skus::kSafeOrigins.cend(),
                 std::back_inserter(isolated_origin_list),
                 [](auto& url) { return url::Origin::Create(GURL(url)); });

  if (crux_search::IsDefaultAPIEnabled()) {
    std::transform(crux_search::kVettedHosts.cbegin(),
                   crux_search::kVettedHosts.cend(),
                   std::back_inserter(isolated_origin_list),
                   [](auto& url) { return url::Origin::Create(GURL(url)); });
  }

  auto origins_from_chrome =
      ChromeContentBrowserClient::GetOriginsRequiringDedicatedProcess();
  std::move(std::begin(origins_from_chrome), std::end(origins_from_chrome),
            std::back_inserter(isolated_origin_list));

  return isolated_origin_list;
}

bool CruxContentBrowserClient::OverrideWebPreferencesAfterNavigation(
    WebContents* web_contents,
    content::SiteInstance& main_frame_site,
    WebPreferences* prefs) {
  bool changed =
      ChromeContentBrowserClient::OverrideWebPreferencesAfterNavigation(
          web_contents, main_frame_site, prefs);

  return UpdateGlobalPrivacyControlWebPreference(web_contents, prefs) ||
         changed;
}

void CruxContentBrowserClient::OverrideWebPreferences(
    WebContents* web_contents,
    content::SiteInstance& main_frame_site,
    WebPreferences* web_prefs) {
  ChromeContentBrowserClient::OverrideWebPreferences(
      web_contents, main_frame_site, web_prefs);
  UpdateGlobalPrivacyControlWebPreference(web_contents, web_prefs);

  // WebPreferences are rebuilt from defaults on every recompute (theme, font
  // and other pref changes), so derive `is_tor_window` here. Otherwise the
  // renderer would drop its Tor-only restrictions (e.g. RTCPeerConnection).
  web_prefs->is_tor_window = web_contents->GetBrowserContext()->IsTor();

  if (Profile* profile =
          Profile::FromBrowserContext(web_contents->GetBrowserContext())) {
    const crux_mouse::ArrowScrollSettings arrow_scroll =
        crux_mouse::GetArrowScrollSettings(*profile->GetPrefs());
    web_prefs->crux_arrow_scroll_acceleration_enabled =
        arrow_scroll.acceleration_enabled;
    web_prefs->crux_arrow_scroll_base_speed = arrow_scroll.base_speed;
    web_prefs->crux_arrow_scroll_max_speed = arrow_scroll.max_speed;
  }

#if BUILDFLAG(ENABLE_PLAYLIST)
  if (playlist::PlaylistBackgroundWebContentsHelper::FromWebContents(
          web_contents)) {
    web_prefs->force_cosmetic_filtering = true;
  }
#endif  // BUILDFLAG(ENABLE_PLAYLIST)
}

blink::UserAgentMetadata CruxContentBrowserClient::GetUserAgentMetadata() {
  blink::UserAgentMetadata metadata =
      ChromeContentBrowserClient::GetUserAgentMetadata();
  // Expect the brand version lists to have brand version, chromium_version, and
  // greased version.
  base::CommandLine* command_line = base::CommandLine::ForCurrentProcess();
  if (command_line->HasSwitch(embedder_support::kUserAgent)) {
    return metadata;
  }
  DCHECK_EQ(3UL, metadata.brand_version_list.size());
  DCHECK_EQ(3UL, metadata.brand_full_version_list.size());
  // Zero out the last 3 version components in full version list versions.
  for (auto& brand_version : metadata.brand_full_version_list) {
    base::Version version(brand_version.version);
    brand_version.version =
        base::StrCat({base::NumberToString(version.components()[0]), ".0.0.0"});
  }
  // Zero out the last 3 version components in full version.
  base::Version version(metadata.full_version);
  metadata.full_version =
      base::StrCat({base::NumberToString(version.components()[0]), ".0.0.0"});
  return metadata;
}

std::optional<GURL> CruxContentBrowserClient::SanitizeURL(
    content::RenderFrameHost* render_frame_host,
    const GURL& url) {
  if (!base::FeatureList::IsEnabled(features::kCruxCopyCleanLinkFromJs)) {
    return std::nullopt;
  }
  CHECK(render_frame_host);
  CHECK(render_frame_host->GetBrowserContext());
  auto* url_sanitizer_service =
      crux::URLSanitizerServiceFactory::GetForBrowserContext(
          render_frame_host->GetBrowserContext());
  CHECK(url_sanitizer_service);
  if (!url_sanitizer_service->CheckJsPermission(
          render_frame_host->GetLastCommittedURL())) {
    return std::nullopt;
  }
  const GURL& sanitized_url = url_sanitizer_service->SanitizeURL(url);
  if (sanitized_url == url) {
    // No actual replacements were made.
    return std::nullopt;
  }
  return sanitized_url;
}

bool CruxContentBrowserClient::IsWindowsRecallDisabled() {
#if BUILDFLAG(IS_WIN)
  return windows_recall::IsWindowsRecallDisabled(
      g_browser_process->local_state());
#else
  return false;
#endif
}

bool CruxContentBrowserClient::ShouldInheritStoragePartition(
    const content::StoragePartitionConfig& partition_config) const {
#if BUILDFLAG(ENABLE_CONTAINERS)
  return base::FeatureList::IsEnabled(containers::features::kContainers) &&
         containers::IsContainersStoragePartition(partition_config);
#else
  return false;
#endif  // BUILDFLAG(ENABLE_CONTAINERS)
}

bool CruxContentBrowserClient::ShouldUseDefaultHostZoomMapForStoragePartition(
    const content::StoragePartitionConfig& partition_config) const {
#if BUILDFLAG(ENABLE_CONTAINERS)
  return base::FeatureList::IsEnabled(containers::features::kContainers) &&
         containers::IsContainersStoragePartition(partition_config);
#else
  return false;
#endif  // BUILDFLAG(ENABLE_CONTAINERS)
}

bool CruxContentBrowserClient::AllowSignedExchange(
    content::BrowserContext* context) {
  // This override has been introduced due to the deletion of the flag
  // `features::kSignedHTTPExchange`, which was being used to disable signed
  // exchanges.
  return false;
}

#if !BUILDFLAG(IS_ANDROID)
content::HidDelegate* CruxContentBrowserClient::GetHidDelegate() {
  if (!crux_hid_delegate_) {
    crux_hid_delegate_ = std::make_unique<CruxHidDelegate>();
  }
  return crux_hid_delegate_.get();
}
#endif  // !BUILDFLAG(IS_ANDROID)

content::BluetoothDelegate* CruxContentBrowserClient::GetBluetoothDelegate() {
  if (!bluetooth_delegate_) {
    bluetooth_delegate_ = std::make_unique<CruxBluetoothDelegate>(
        std::make_unique<ChromeBluetoothDelegateImplClient>());
  }
  return bluetooth_delegate_.get();
}

bool CruxContentBrowserClient::IsJitDisabledForSite(
    content::BrowserContext* browser_context,
    const GURL& site_url) {
  // When v8-jitless-mode flag is enabled, V8 optimizer
  // settings should disable JIT completely, not just optimizations
  if (!AreV8OptimizationsEnabledForSite(browser_context, std::nullopt,
                                        site_url) &&
      base::FeatureList::IsEnabled(features::kCruxV8JitlessMode)) {
    return true;
  }

  return ChromeContentBrowserClient::IsJitDisabledForSite(browser_context,
                                                          site_url);
}

#if BUILDFLAG(IS_ANDROID)
void CruxContentBrowserClient::GetAdditionalMappedFilesForChildProcess(
    const base::CommandLine& command_line,
    int child_process_id,
    content::PosixFileDescriptorInfo* mappings) {
  ChromeContentBrowserClient::GetAdditionalMappedFilesForChildProcess(
      command_line, child_process_id, mappings);

  // Share crux_resources.pak (opened by the browser via JNI) with child
  // processes. Native-only (javaless) renderers have no JVM and cannot open the
  // APK asset themselves; they load it from this descriptor. Mirrors how Chrome
  // shares resources.pak (see ChromeContentBrowserClient with
  // kAndroidUIResourcesPakDescriptor).
  base::MemoryMappedFile::Region region;
  int fd = ui::GetCruxResourcesPackFd(&region);
  if (fd != -1) {
    mappings->ShareWithRegion(kCruxResourcesPakDescriptor, fd, region);
  }
}
#endif  // BUILDFLAG(IS_ANDROID)
