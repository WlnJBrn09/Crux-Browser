/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/browser/ui/webui/chrome_web_ui_configs.h"

#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_account/features.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_education/buildflags.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "content/public/browser/webui_config_map.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/browser/ui/webui/ai_chat/ai_chat_ui.h"
#include "crux/components/ai_chat/core/common/features.h"
#endif

#define RegisterChromeWebUIConfigs RegisterChromeWebUIConfigs_ChromiumImpl

#include <chrome/browser/ui/webui/chrome_web_ui_configs.cc>
#undef RegisterChromeWebUIConfigs

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/ui/webui/crux_wallet/wallet_page/wallet_page_ui.h"
#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/webui/crux_wallet/wallet_panel/wallet_panel_ui.h"
#endif
#if BUILDFLAG(ENABLE_SNAP)
#include "crux/browser/ui/webui/crux_wallet/snaps_container/snaps_container_ui.h"
#include "crux/components/crux_wallet/common/common_utils.h"
#endif
#endif

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/webui/crux_account/crux_account_ui_desktop.h"
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/ui/webui/crux_rewards/rewards_page_top_ui.h"
#endif
#include "crux/browser/ui/webui/crux_recap/crux_recap_ui.h"
#include "crux/browser/ui/webui/crux_settings_ui.h"
#include "crux/browser/ui/webui/crux_shields/shields_panel_ui.h"
#include "crux/browser/ui/webui/crux_welcome_page/crux_welcome_page_ui.h"
#include "crux/browser/ui/webui/private_new_tab_page/crux_private_new_tab_ui.h"
#include "crux/browser/ui/webui/webcompat_reporter/webcompat_reporter_ui.h"

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/browser/ui/webui/speedreader/speedreader_toolbar_ui.h"
#endif

#else  // !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/webui/crux_account/crux_account_ui_android.h"
#include "crux/browser/ui/webui/new_tab_takeover/android/new_tab_takeover_ui_config.h"
#endif  // !BUILDFLAG(IS_ANDROID)

#include "crux/browser/ui/webui/crux_adblock_internals_ui.h"
#include "crux/browser/ui/webui/crux_adblock_ui.h"

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/ui/webui/ads_internals/ads_internals_ui.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_EDUCATION)
#include "crux/browser/ui/webui/crux_education/crux_education_page_ui.h"
#endif

#if BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
#include "crux/browser/ui/webui/crux_origin_startup/crux_origin_startup_ui.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/browser/ui/webui/email_aliases/email_aliases_panel_ui.h"
#include "crux/browser/ui/webui/email_aliases/email_aliases_promo_ui.h"
#include "crux/components/email_aliases/features.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/browser/ui/webui/psst/crux_psst_dialog_ui.h"
#endif

namespace {

#if !BUILDFLAG(IS_ANDROID)
const GURL GetWebUIConfigURL(const char* scheme, const char* host) {
  return GURL(base::StrCat({scheme, url::kStandardSchemeSeparator, host}));
}
#endif  // !BUILDFLAG(IS_ANDROID)

void RemoveOverridenWebUIs(content::WebUIConfigMap& map) {
#if !BUILDFLAG(IS_ANDROID)
  // Remove NewTabUIConfig. It will be replaced with CruxPrivateNewTabUIConfig.
  // Note that this only handles new tab for private profiles (Private, Tor,
  // Guest). For regular profile the handling is still done in
  // CruxWebUIControllerFactory. We will need to follow up on transitioning
  // CruxNewTabUI to using WebUIConfig. Currently, we can't add both
  // CruxPrivateNewTabUI and CruxNewTabUI configs to the map because they
  // use the same origin (content::kChromeUIScheme +
  // chrome::kChromeUINewTabHost).
  map.RemoveConfig(
      GetWebUIConfigURL(content::kChromeUIScheme, chrome::kChromeUINewTabHost));
  // Remove SettingsUIConfig. It will be replaced with CruxSettingsUIConfig.
  map.RemoveConfig(GetWebUIConfigURL(content::kChromeUIScheme,
                                     chrome::kChromeUISettingsHost));
#endif  // !BUILDFLAG(IS_ANDROID)
}

}  // namespace

void RegisterChromeWebUIConfigs() {
  RegisterChromeWebUIConfigs_ChromiumImpl();

  auto& map = content::WebUIConfigMap::GetInstance();
  // Remove configs for Chromium WebUIs that we replace with our own WebUIs.
  // The map doesn't allow for multiple entries for the same origin, so the
  // upstream configs must be removed before we can add our own configs.
  RemoveOverridenWebUIs(map);

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  map.AddWebUIConfig(std::make_unique<crux_wallet::WalletPageUIConfig>());
#if !BUILDFLAG(IS_ANDROID)
  map.AddWebUIConfig(std::make_unique<WalletPanelUIConfig>());
#endif
#if BUILDFLAG(ENABLE_SNAP)
  if (crux_wallet::IsSnapFeatureEnabled()) {
    map.AddWebUIConfig(
        std::make_unique<crux_wallet::SnapsContainerUIConfig>());
  }
#endif
#endif

#if !BUILDFLAG(IS_ANDROID)
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  map.AddWebUIConfig(std::make_unique<crux_rewards::RewardsPageTopUIConfig>());
#endif
  map.AddWebUIConfig(std::make_unique<CruxPrivateNewTabUIConfig>());
  map.AddWebUIConfig(std::make_unique<CruxSettingsUIConfig>());
  map.AddWebUIConfig(std::make_unique<CruxWelcomePageUIConfig>());
  map.AddWebUIConfig(std::make_unique<CruxRecapUIConfig>());
  map.AddWebUIConfig(std::make_unique<ShieldsPanelUIConfig>());
#if BUILDFLAG(ENABLE_SPEEDREADER)
  map.AddWebUIConfig(std::make_unique<SpeedreaderToolbarUIConfig>());
#endif
  map.AddWebUIConfig(
      std::make_unique<webcompat_reporter::WebcompatReporterUIConfig>());
  if (crux_account::features::IsCruxAccountEnabled()) {
    map.AddWebUIConfig(std::make_unique<CruxAccountUIDesktopConfig>());
  }
#else   // !BUILDFLAG(IS_ANDROID)
  map.AddWebUIConfig(std::make_unique<NewTabTakeoverUIConfig>());
  if (crux_account::features::IsCruxAccountEnabled()) {
    map.AddWebUIConfig(std::make_unique<CruxAccountUIAndroidConfig>());
  }
#endif  // !BUILDFLAG(IS_ANDROID)
  map.AddWebUIConfig(std::make_unique<CruxAdblockUIConfig>());
  map.AddWebUIConfig(std::make_unique<CruxAdblockInternalsUIConfig>());
#if BUILDFLAG(ENABLE_CRUX_ADS)
  map.AddWebUIConfig(std::make_unique<AdsInternalsUIConfig>());
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (ai_chat::features::IsAIChatEnabled()) {
    map.AddWebUIConfig(std::make_unique<AIChatUIConfig>());
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_EDUCATION)
  map.AddWebUIConfig(std::make_unique<CruxEducationPageUIConfig>());
#endif

#if BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
  map.AddWebUIConfig(std::make_unique<CruxOriginStartupUIConfig>());
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  if (email_aliases::features::IsEmailAliasesEnabled()) {
    map.AddWebUIConfig(std::make_unique<EmailAliasesPanelUIConfig>());
    map.AddWebUIConfig(std::make_unique<EmailAliasesPromoUIConfig>());
  }
#endif

#if BUILDFLAG(ENABLE_PSST)
  map.AddWebUIConfig(std::make_unique<psst::CruxPsstDialogUIConfig>());
#endif
}
