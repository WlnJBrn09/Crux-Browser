/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CONSTANTS_WEBUI_URL_CONSTANTS_H_
#define CRUX_COMPONENTS_CONSTANTS_WEBUI_URL_CONSTANTS_H_

#include <string_view>

#include "base/containers/fixed_flat_set.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "build/build_config.h"

inline constexpr char kCruxAccountHost[] = "account";
inline constexpr char kCruxAccountURL[] = "chrome://account/";
inline constexpr char kAdblockHost[] = "adblock";
inline constexpr char kAdblockInternalsHost[] = "adblock-internals";
inline constexpr char kAdblockJS[] = "crux_adblock.js";
inline constexpr char kSkusInternalsHost[] = "skus-internals";
inline constexpr char kAdsInternalsHost[] = "ads-internals";
inline constexpr char kNewTabTakeoverHost[] = "new-tab-takeover";
inline constexpr char kWebcompatReporterHost[] = "webcompat";
inline constexpr char kRewardsPageHost[] = "rewards";
inline constexpr char kRewardsPageURL[] = "chrome://rewards/";
inline constexpr char kRewardsPageTopHost[] = "rewards.top-chrome";
inline constexpr char kRewardsPageTopURL[] = "chrome://rewards.top-chrome";
inline constexpr char kRewardsInternalsHost[] = "rewards-internals";
inline constexpr char kWelcomeHost[] = "welcome";
inline constexpr char kWelcomeURL[] = "chrome://welcome/";
inline constexpr char kWelcomeJS[] = "crux_welcome.js";
inline constexpr char kCruxNewTabJS[] = "crux_new_tab.js";
inline constexpr char kCruxNewsHost[] = "news";
inline constexpr char kCruxNewsURL[] = "chrome-untrusted://news/";
inline constexpr char kCruxNewsInternalsHost[] = "news-internals";
inline constexpr char kCruxUIAdblockURL[] = "chrome://adblock/";
inline constexpr char kCruxUIWebcompatReporterURL[] = "chrome://webcompat/";
inline constexpr char kVPNPanelURL[] =
    "chrome-untrusted://vpn-panel.top-chrome/";
inline constexpr char kVPNPanelHost[] = "vpn-panel.top-chrome";
inline constexpr char kExtensionSettingsURL[] = "crux://settings/extensions";
inline constexpr char kCruxSyncPath[] = "cruxSync";
inline constexpr char kCruxSyncSetupPath[] = "cruxSync/setup";
inline constexpr char kTorInternalsHost[] = "tor-internals";
inline constexpr char kShieldsPanelURL[] = "chrome://crux-shields.top-chrome";
inline constexpr char kShieldsPanelHost[] = "crux-shields.top-chrome";
inline constexpr char kCookieListOptInHost[] = "cookie-list-opt-in.top-chrome";
inline constexpr char kCookieListOptInURL[] =
    "chrome://cookie-list-opt-in.top-chrome";
inline constexpr char kContentFiltersPath[] = "shields/filters";
inline constexpr char kPlaylistHost[] = "playlist";
inline constexpr char kPlaylistURL[] = "chrome-untrusted://playlist/";
inline constexpr char kPlaylistPlayerHost[] = "playlist-player";
inline constexpr char kPlaylistPlayerURL[] =
    "chrome-untrusted://playlist-player/";
inline constexpr char kSpeedreaderPanelURL[] =
    "chrome://crux-speedreader.top-chrome";
inline constexpr char kSpeedreaderPanelHost[] = "crux-speedreader.top-chrome";
inline constexpr char kShortcutsURL[] = "chrome://settings/system/shortcuts";
inline constexpr char kAIChatUIURL[] = "chrome://leo-ai/";
inline constexpr char kAIChatUIHost[] = "leo-ai";
inline constexpr char kAIChatSettingsURL[] = "crux://settings/leo-ai/";
inline constexpr char kAIChatUntrustedConversationUIURL[] =
    "chrome-untrusted://leo-ai-conversation-entries/";
inline constexpr char kAIChatUntrustedConversationUIHost[] =
    "leo-ai-conversation-entries";
inline constexpr char kCruxGettingStartedURL[] = "chrome://getting-started/";
inline constexpr char kCruxGettingStartedHost[] = "getting-started";
inline constexpr char kRewriterUIURL[] = "chrome://rewriter/";
inline constexpr char kRewriterUIHost[] = "rewriter";

inline constexpr char16_t kTransactionSimulationLearnMoreURL[] =
    u"https://github.com/brave/brave-browser/wiki/Transaction-Simulation";

inline constexpr char kNTPDynamicNewTabTakeoverUrl[] =
    "chrome-untrusted://new-tab-takeover/";

inline constexpr char kCruxUINewTabURL[] = "chrome://newtab/";

inline constexpr char kCruxUINewTabTakeoverURL[] =
    "chrome://new-tab-takeover/";

// Hosts that are allowed to be installed as PWAs, which is usually
// a blocked action for WebUIs. In Chromium, the "password-manager" host
// is already allowed.
inline constexpr auto kInstallablePWAWebUIHosts =
#if BUILDFLAG(ENABLE_AI_CHAT)
    base::MakeFixedFlatSet<std::string_view>({kAIChatUIHost});
#else
    base::fixed_flat_set<std::string_view, 0>{};
#endif

#endif  // CRUX_COMPONENTS_CONSTANTS_WEBUI_URL_CONSTANTS_H_
