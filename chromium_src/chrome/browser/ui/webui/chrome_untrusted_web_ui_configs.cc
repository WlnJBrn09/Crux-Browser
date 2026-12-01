/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "chrome/browser/ui/webui/chrome_untrusted_web_ui_configs.h"

#include "base/feature_list.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/local_ai/buildflags/buildflags.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "build/build_config.h"
#include "content/public/browser/webui_config_map.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/ui/webui/crux_wallet/ledger/ledger_ui.h"
#include "crux/browser/ui/webui/crux_wallet/line_chart/line_chart_ui.h"
#include "crux/browser/ui/webui/crux_wallet/market/market_ui.h"
#include "crux/browser/ui/webui/crux_wallet/nft/nft_ui.h"
#include "crux/browser/ui/webui/crux_wallet/polkadot/polkadot_ui.h"
#include "crux/browser/ui/webui/crux_wallet/trezor/trezor_ui.h"
#include "crux/components/crux_wallet/common/common_utils.h"
#if BUILDFLAG(ENABLE_SNAP)
#include "crux/browser/ui/webui/crux_wallet/snap_host/snap_host_ui.h"
#endif  // BUILDFLAG(ENABLE_SNAP)
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/browser/ui/webui/ai_chat/ai_chat_untrusted_conversation_ui.h"
#include "crux/browser/ui/webui/ai_chat/chart_display_ui.h"
#include "crux/browser/ui/webui/ai_chat/code_sandbox_ui.h"
#include "crux/browser/ui/webui/ai_chat/leo_workspace_ui.h"
#include "crux/components/ai_chat/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS) && !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/webui/crux_news/crux_news_ui.h"
#include "crux/components/crux_news/common/features.h"
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS) && !BUILDFLAG(IS_ANDROID)

#if BUILDFLAG(ENABLE_CRUX_VPN)
#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/webui/crux_vpn/vpn_panel_ui.h"
#endif  // !BUILDFLAG(IS_ANDROID)
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#endif  // BUILDFLAG(ENABLE_CRUX_VPN)

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
#include "crux/browser/ui/webui/playlist_ui.h"
#include "crux/components/playlist/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_LOCAL_AI)
#include "crux/browser/ui/webui/local_ai/on_device_speech_recognition_worker_ui.h"
#include "crux/components/local_ai/core/features.h"
#endif

#define RegisterChromeUntrustedWebUIConfigs \
  RegisterChromeUntrustedWebUIConfigs_ChromiumImpl

#include <chrome/browser/ui/webui/chrome_untrusted_web_ui_configs.cc>

#undef RegisterChromeUntrustedWebUIConfigs

void RegisterChromeUntrustedWebUIConfigs() {
  RegisterChromeUntrustedWebUIConfigs_ChromiumImpl();
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
      std::make_unique<market::UntrustedMarketUIConfig>());
  content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
      std::make_unique<nft::UntrustedNftUIConfig>());
  content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
      std::make_unique<line_chart::UntrustedLineChartUIConfig>());
#if !BUILDFLAG(IS_ANDROID)
  content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
      std::make_unique<ledger::UntrustedLedgerUIConfig>());
  content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
      std::make_unique<trezor::UntrustedTrezorUIConfig>());
#if BUILDFLAG(ENABLE_SNAP)
  if (crux_wallet::IsSnapFeatureEnabled()) {
    content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
        std::make_unique<snap_host::UntrustedSnapHostUIConfig>());
  }
#endif  // BUILDFLAG(ENABLE_SNAP)
  content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
      std::make_unique<polkadot::UntrustedPolkadotUIConfig>());
#endif  // !BUILDFLAG(IS_ANDROID)
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)
#if BUILDFLAG(ENABLE_LOCAL_AI)
  if (base::FeatureList::IsEnabled(local_ai::kCruxOnDeviceSpeechRecognition)) {
    content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
        std::make_unique<
            local_ai::UntrustedOnDeviceSpeechRecognitionWorkerUIConfig>());
  }
#endif
#if !BUILDFLAG(IS_ANDROID)
#if BUILDFLAG(ENABLE_CRUX_VPN)
  if (crux_vpn::IsCruxVPNFeatureEnabled()) {
    content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
        std::make_unique<UntrustedVPNPanelUIConfig>());
  }
#endif  // BUILDFLAG(ENABLE_CRUX_VPN)
#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
  if (base::FeatureList::IsEnabled(playlist::features::kPlaylist)) {
    content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
        std::make_unique<playlist::UntrustedPlaylistUIConfig>());
    content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
        std::make_unique<playlist::UntrustedPlaylistPlayerUIConfig>());
  }
#endif  // BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
#endif  // !BUILDFLAG(IS_ANDROID)
#if BUILDFLAG(ENABLE_AI_CHAT)
  if (ai_chat::features::IsAIChatEnabled()) {
    content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
        std::make_unique<AIChatUntrustedConversationUIConfig>());
    content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
        std::make_unique<ai_chat::ChartDisplayUIConfig>());
    content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
        std::make_unique<ai_chat::CodeSandboxUIConfig>());
    content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
        std::make_unique<ai_chat::LeoWorkspaceUIConfig>());
  }
#endif  // BUILDFLAG(ENABLE_AI_CHAT)
#if BUILDFLAG(ENABLE_CRUX_NEWS) && !BUILDFLAG(IS_ANDROID)
  if (base::FeatureList::IsEnabled(crux_news::features::kCruxNewsSidebar)) {
    content::WebUIConfigMap::GetInstance().AddUntrustedWebUIConfig(
        std::make_unique<CruxNewsUIConfig>());
  }
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS) && !BUILDFLAG(IS_ANDROID)
}
