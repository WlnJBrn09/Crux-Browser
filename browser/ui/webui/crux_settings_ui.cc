/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/crux_settings_ui.h"

#include <memory>
#include <string>
#include <utility>

#include "base/check_deref.h"
#include "base/compiler_specific.h"
#include "base/feature_list.h"
#include "base/strings/strcat.h"
#include "crux/crux_domains/service_domains.h"
#include "crux/browser/crux_account/crux_account_service_factory.h"
#include "crux/browser/crux_origin/crux_origin_service_factory.h"
#include "crux/browser/resources/settings/grit/crux_settings_resources.h"
#include "crux/browser/resources/settings/grit/crux_settings_resources_map.h"
#include "crux/browser/shell_integrations/buildflags/buildflags.h"
#include "crux/browser/ui/commands/accelerator_service_factory.h"
#include "crux/browser/ui/page_info/features.h"
#include "crux/browser/ui/webui/settings/crux_account/crux_account_dialog_opener.h"
#include "crux/browser/ui/webui/settings/crux_adblock_handler.h"
#include "crux/browser/ui/webui/settings/crux_appearance_handler.h"
#include "crux/browser/ui/webui/settings/crux_default_extensions_handler.h"
#include "crux/browser/ui/webui/settings/crux_privacy_handler.h"
#include "crux/browser/ui/webui/settings/crux_sync_handler.h"
#include "crux/browser/ui/webui/settings/default_crux_shields_handler.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_account/crux_account_service.h"
#include "crux/components/crux_account/features.h"
#include "crux/components/crux_origin/crux_origin_service.h"
#include "crux/components/crux_origin/crux_origin_settings_handler_impl.h"
#include "crux/components/crux_origin/crux_origin_utils.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/features.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/crux_wayback_machine/buildflags/buildflags.h"
#include "crux/components/commander/common/features.h"
#include "crux/components/commands/common/commands.mojom.h"
#include "crux/components/commands/common/features.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/search_engines/crux_prepopulated_engines.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/version_info/version_info.h"
#include "crux/ui/webui/crux_color_change_listener/crux_color_change_handler.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/regional_capabilities/regional_capabilities_service_factory.h"
#include "chrome/browser/ui/tabs/features.h"
#include "chrome/browser/ui/webui/settings/metrics_reporting_handler.h"
#include "components/policy/policy_constants.h"
#include "components/regional_capabilities/regional_capabilities_country_id.h"
#include "components/regional_capabilities/regional_capabilities_service.h"
#include "components/sync/base/command_line_switches.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_ui_data_source.h"
#include "content/public/common/content_features.h"
#include "extensions/buildflags/buildflags.h"
#include "net/base/features.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/browser/ai_chat/ai_chat_settings_helper.h"
#include "crux/browser/ai_chat/ollama/ollama_service_factory.h"
#include "crux/browser/ui/webui/settings/crux_settings_leo_assistant_handler.h"
#include "crux/components/ai_chat/core/browser/customization_settings_handler.h"
#include "crux/components/ai_chat/core/browser/ollama/ollama_service.h"
#include "crux/components/ai_chat/core/browser/utils.h"
#include "crux/components/ai_chat/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_util.h"
#endif

#if BUILDFLAG(ENABLE_PIN_SHORTCUT)
#include "crux/browser/ui/webui/settings/pin_shortcut_handler.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/common/features.h"
#include "crux/components/speedreader/speedreader_pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#include "crux/browser/crux_vpn/vpn_utils.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#if BUILDFLAG(IS_WIN)
#include "crux/browser/ui/webui/settings/crux_vpn/crux_vpn_handler.h"
#endif
#endif

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
#include "crux/components/crux_wayback_machine/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
#include "crux/components/playlist/core/common/features.h"
#include "crux/components/playlist/core/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/ui/webui/settings/crux_tor_handler.h"
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS)
#include "crux/browser/ui/webui/settings/crux_extensions_manifest_v2_handler.h"
#include "crux/browser/ui/webui/settings/crux_tor_snowflake_extension_handler.h"
#include "extensions/common/extension_features.h"
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
#include "crux/components/containers/core/browser/containers_settings_handler.h"
#include "crux/components/containers/core/common/features.h"
#endif
#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
#include "crux/components/traffic_control/core/browser/traffic_control_settings_handler.h"
#include "crux/components/traffic_control/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/crux_wallet/crux_wallet_context_utils.h"
#include "crux/browser/ui/webui/settings/crux_wallet_handler.h"
#include "crux/components/crux_wallet/common/common_utils.h"
#include "crux/components/crux_wallet/common/features.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/browser/email_aliases/email_aliases_service_factory.h"
#include "crux/components/email_aliases/email_aliases.mojom.h"
#include "crux/components/email_aliases/email_aliases_service.h"
#include "crux/components/email_aliases/features.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/components/psst/core/common/features.h"
#endif

namespace {

bool IsLocaleJapan(Profile* profile) {
  if (auto* regional_capabilities = regional_capabilities::
          RegionalCapabilitiesServiceFactory::GetForProfile(profile)) {
    return regional_capabilities->GetCountryId() ==
           regional_capabilities::CountryIdHolder(
               country_codes::CountryId("JP"));
  }
  return false;
}

}  // namespace

CruxSettingsUI::CruxSettingsUI(content::WebUI* web_ui) : SettingsUI(web_ui) {
  web_ui->AddMessageHandler(
      std::make_unique<settings::MetricsReportingHandler>());
  web_ui->AddMessageHandler(std::make_unique<CruxPrivacyHandler>());
  web_ui->AddMessageHandler(std::make_unique<DefaultCruxShieldsHandler>());
  web_ui->AddMessageHandler(std::make_unique<CruxDefaultExtensionsHandler>());
  web_ui->AddMessageHandler(std::make_unique<CruxAppearanceHandler>());
  web_ui->AddMessageHandler(std::make_unique<CruxSyncHandler>());
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  web_ui->AddMessageHandler(std::make_unique<CruxWalletHandler>());
#endif
  web_ui->AddMessageHandler(std::make_unique<CruxAdBlockHandler>());
#if BUILDFLAG(ENABLE_AI_CHAT)
  web_ui->AddMessageHandler(
      std::make_unique<settings::CruxLeoAssistantHandler>());
#endif

#if BUILDFLAG(ENABLE_TOR)
  web_ui->AddMessageHandler(std::make_unique<CruxTorHandler>());
#endif
#if BUILDFLAG(ENABLE_EXTENSIONS)
  web_ui->AddMessageHandler(
      std::make_unique<CruxTorSnowflakeExtensionHandler>());
  if (base::FeatureList::IsEnabled(
          extensions_mv2::features::kExtensionsManifestV2)) {
    web_ui->AddMessageHandler(
        std::make_unique<CruxExtensionsManifestV2Handler>());
  }
#endif
#if BUILDFLAG(ENABLE_PIN_SHORTCUT)
  web_ui->AddMessageHandler(std::make_unique<PinShortcutHandler>());
#endif
#if BUILDFLAG(IS_WIN) && BUILDFLAG(ENABLE_CRUX_VPN)
  if (crux_vpn::IsCruxVPNEnabled(Profile::FromWebUI(web_ui))) {
    web_ui->AddMessageHandler(
        std::make_unique<CruxVpnHandler>(Profile::FromWebUI(web_ui)));
  }
#endif
}

CruxSettingsUI::~CruxSettingsUI() = default;

// static
void CruxSettingsUI::AddResources(content::WebUIDataSource* html_source,
                                   Profile* profile) {
  html_source->AddResourcePaths(kCruxSettingsResources);

  html_source->AddBoolean("isSyncDisabled", !syncer::IsSyncAllowedByFlag());
  html_source->AddString(
      "cruxProductVersion",
      version_info::GetCruxVersionWithoutChromiumMajorVersion());
  html_source->AddBoolean(
      "isIdleDetectionFeatureEnabled",
      base::FeatureList::IsEnabled(features::kIdleDetection));
#if BUILDFLAG(ENABLE_CRUX_VPN)
  html_source->AddBoolean("isCruxVPNEnabled",
                          crux_vpn::IsCruxVPNEnabled(profile));
#if BUILDFLAG(IS_MAC) && BUILDFLAG(ENABLE_CRUX_VPN_WIREGUARD)
  html_source->AddBoolean(
      "isCruxVPNWireguardEnabledOnMac",
      base::FeatureList::IsEnabled(
          crux_vpn::features::kCruxVPNEnableWireguardForOSX));
#endif  // BUILDFLAG(IS_MAC) && BUILDFLAG(ENABLE_CRUX_VPN_WIREGUARD)
#endif  // BUILDFLAG(ENABLE_CRUX_VPN)
#if BUILDFLAG(ENABLE_SPEEDREADER)
  html_source->AddBoolean(
      "isSpeedreaderAllowed",
      base::FeatureList::IsEnabled(
          speedreader::features::kSpeedreaderFeature) &&
          (profile->GetPrefs()->GetBoolean(speedreader::kSpeedreaderEnabled) ||
           !profile->GetPrefs()->IsManagedPreference(
               speedreader::kSpeedreaderEnabled)));
#endif
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  html_source->AddBoolean("isCardanoDappSupportFeatureEnabled",
                          crux_wallet::IsCardanoDAppSupportEnabled());
  html_source->AddBoolean("isCruxWalletAllowed",
                          crux_wallet::IsAllowedForContext(profile));
#endif
  html_source->AddBoolean("isForgetFirstPartyStorageFeatureEnabled",
                          base::FeatureList::IsEnabled(
                              net::features::kCruxForgetFirstPartyStorage));
  html_source->AddBoolean(
      "isBlockElementFeatureEnabled",
      base::FeatureList::IsEnabled(
          crux_shields::features::kCruxShieldsElementPicker));
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  html_source->AddBoolean("isCruxRewardsSupported",
                          crux_rewards::IsSupportedForProfile(profile));
#else
  html_source->AddBoolean("isCruxRewardsSupported", false);
#endif
  html_source->AddBoolean(
      "areShortcutsSupported",
      base::FeatureList::IsEnabled(commands::features::kCruxCommands));

  html_source->AddBoolean("shouldExposeElementsForTesting",
                          ShouldExposeElementsForTesting());

  html_source->AddBoolean("enable_extensions", BUILDFLAG(ENABLE_EXTENSIONS));

  html_source->AddBoolean("extensionsManifestV2Feature",
                          base::FeatureList::IsEnabled(
                              extensions_mv2::features::kExtensionsManifestV2));

#if BUILDFLAG(ENABLE_AI_CHAT)
  html_source->AddBoolean("isLeoAssistantAllowed",
                          ai_chat::IsAIChatEnabled(profile->GetPrefs()));
  html_source->AddBoolean("isLeoAssistantHistoryAllowed",
                          ai_chat::features::IsAIChatHistoryEnabled());
#endif

#if BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
  // Sponsored Ads is tied to Crux Rewards, which is compiled out of Crux
  // Origin branded builds, so the setting is never available there.
  html_source->AddBoolean("isSponsoredAdsAllowed", false);
#else
  html_source->AddBoolean("isSponsoredAdsAllowed",
                          !profile->GetPrefs()->GetBoolean(
                              crux_rewards::prefs::kDisabledByPolicy));
#endif
#if BUILDFLAG(ENABLE_PLAYLIST)
  html_source->AddBoolean(
      "isPlaylistFeatureEnabled",
      base::FeatureList::IsEnabled(playlist::features::kPlaylist));
  html_source->AddBoolean(
      "isPlaylistDisabledByPolicy",
      profile->GetPrefs()->IsManagedPreference(
          playlist::kPlaylistEnabledPref) &&
          !profile->GetPrefs()->GetBoolean(playlist::kPlaylistEnabledPref));
#else
  html_source->AddBoolean("isPlaylistFeatureEnabled", false);
  html_source->AddBoolean("isPlaylistDisabledByPolicy", false);
#endif  // BUILDFLAG(ENABLE_PLAYLIST)

  html_source->AddBoolean(
      "showCommandsInOmnibox",
      base::FeatureList::IsEnabled(features::kCruxCommandsInOmnibox));
  html_source->AddBoolean(
      "isSharedPinnedTabsEnabled",
      base::FeatureList::IsEnabled(tabs::kCruxSharedPinnedTabs));
#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  html_source->AddBoolean(
      "isEmailAliasesEnabled",
      email_aliases::features::IsEmailAliasesEnabled() &&
          email_aliases::EmailAliasesServiceFactory::GetServiceForProfile(
              profile));
#endif
#if BUILDFLAG(ENABLE_PSST)
  auto* crux_origin_service =
      crux_origin::CruxOriginServiceFactory::GetForProfile(profile);
  bool is_managed_by_crux_origin = false;
  if (crux_origin_service) {
    is_managed_by_crux_origin =
        crux_origin_service->IsPolicyControlledByCruxOrigin(
            policy::key::kPsstEnabled);
  }

  html_source->AddBoolean("isPsstEnabled", base::FeatureList::IsEnabled(
                                               psst::features::kEnablePsst) &&
                                               is_managed_by_crux_origin);
#endif
#if BUILDFLAG(ENABLE_CONTAINERS)
  html_source->AddBoolean(
      "isContainersEnabled",
      base::FeatureList::IsEnabled(containers::features::kContainers));
#endif
#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
  html_source->AddBoolean(
      "isTrafficControlEnabled",
      base::FeatureList::IsEnabled(traffic_control::features::kTrafficControl));
#endif
  html_source->AddBoolean(
      "isCruxAccountEnabled",
      crux_account::features::IsCruxAccountEnabledForProfile(
          CHECK_DEREF(profile->GetPrefs())));
  html_source->AddBoolean("isCruxOriginBrandedBuild",
                          BUILDFLAG(IS_CRUX_ORIGIN_BRANDED));
  html_source->AddBoolean("isCruxOriginPurchased",
                          crux_origin::IsCruxOriginPurchased());
  html_source->AddBoolean("isCruxOriginFeatureEnabled",
                          crux_origin::IsCruxOriginFeatureEnabled());
  // STAGING for unofficial builds; official builds always resolve to prod.
  html_source->AddString(
      "cruxOriginBuyUrl",
      base::StrCat(
          {"https://",
           crux_domains::GetServicesDomain(
               "account", crux_domains::ServicesEnvironment::STAGING),
           "/?intent=checkout&product=origin&mtm_campaign=browser-settings"}));
  html_source->AddString(
      "cruxOriginRestoreUrl",
      base::StrCat(
          {"https://",
           crux_domains::GetServicesDomain(
               "account", crux_domains::ServicesEnvironment::STAGING),
           "/?intent=recover&product=origin&mtm_campaign=browser-settings"}));
  html_source->AddBoolean("isTreeTabsFlagEnabled",
                          base::FeatureList::IsEnabled(tabs::kCruxTreeTab));
  html_source->AddBoolean(
      "isScrollableHorizontalTabStripEnabled",
      base::FeatureList::IsEnabled(tabs::kCruxScrollableTabStrip));
  html_source->AddString("cruxSearchEngineName",
                         TemplateURLPrepopulateData::crux_search.name);
  html_source->AddBoolean("isLocaleJapan", IsLocaleJapan(profile));
  html_source->AddBoolean(
      "isHideVerticalTabCompletelyFlagEnabled",
      base::FeatureList::IsEnabled(tabs::kCruxVerticalTabHideCompletely));
  html_source->AddBoolean(
      "isShowCruxShieldsInPageInfoEnabled",
      page_info::features::IsShowCruxShieldsInPageInfoEnabled());
  html_source->AddBoolean("isUpstreamVerticalTabsFeatureEnabled",
                          tabs::IsUpstreamVerticalTabsForceEnabled());
}

// static
bool& CruxSettingsUI::ShouldExposeElementsForTesting() {
  static bool expose_elements = false;
  return expose_elements;
}

void CruxSettingsUI::BindInterface(
    mojo::PendingReceiver<commands::mojom::CommandsService> pending_receiver) {
  commands::AcceleratorServiceFactory::GetForContext(
      web_ui()->GetWebContents()->GetBrowserContext())
      ->BindInterface(std::move(pending_receiver));
}

#if BUILDFLAG(ENABLE_AI_CHAT)
void CruxSettingsUI::BindInterface(
    mojo::PendingReceiver<ai_chat::mojom::AIChatSettingsHelper>
        pending_receiver) {
  auto helper = std::make_unique<ai_chat::AIChatSettingsHelper>(
      web_ui()->GetWebContents()->GetBrowserContext());
  MakeOwnedReceiver(std::move(helper), std::move(pending_receiver));
}

void CruxSettingsUI::BindInterface(
    mojo::PendingReceiver<ai_chat::mojom::CustomizationSettingsHandler>
        pending_receiver) {
  auto handler = std::make_unique<ai_chat::CustomizationSettingsHandler>(
      user_prefs::UserPrefs::Get(
          web_ui()->GetWebContents()->GetBrowserContext()));
  MakeOwnedReceiver(std::move(handler), std::move(pending_receiver));
}

void CruxSettingsUI::BindInterface(
    mojo::PendingReceiver<ai_chat::mojom::OllamaService> pending_receiver) {
  auto* profile = Profile::FromWebUI(web_ui());
  auto* ollama_service = ai_chat::OllamaServiceFactory::GetForProfile(profile);
  if (ollama_service) {
    ollama_service->BindReceiver(std::move(pending_receiver));
  }
}
#endif

void CruxSettingsUI::BindInterface(
    mojo::PendingReceiver<crux_account::mojom::Authentication>
        pending_receiver) {
  auto* profile = Profile::FromWebUI(web_ui());
  auto* crux_account_service =
      crux_account::CruxAccountServiceFactory::GetFor(profile);
  CHECK_DEREF(crux_account_service).BindInterface(std::move(pending_receiver));
}

void CruxSettingsUI::BindInterface(
    mojo::PendingReceiver<crux_account::mojom::DialogOpener>
        pending_receiver) {
  MakeOwnedReceiver(std::make_unique<crux_account::CruxAccountDialogOpener>(
                        CHECK_DEREF(web_ui())),
                    std::move(pending_receiver));
}

#if BUILDFLAG(ENABLE_CONTAINERS)
void CruxSettingsUI::BindInterface(
    mojo::PendingReceiver<containers::mojom::ContainersSettingsHandler>
        pending_receiver) {
  if (!base::FeatureList::IsEnabled(containers::features::kContainers)) {
    return;
  }
  auto handler = std::make_unique<containers::ContainersSettingsHandler>(
      user_prefs::UserPrefs::Get(
          web_ui()->GetWebContents()->GetBrowserContext()));
  MakeOwnedReceiver(std::move(handler), std::move(pending_receiver));
}
#endif  // BUILDFLAG(ENABLE_CONTAINERS)

#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
void CruxSettingsUI::BindInterface(
    mojo::PendingReceiver<traffic_control::mojom::TrafficControlSettingsHandler>
        pending_receiver) {
  if (!base::FeatureList::IsEnabled(
          traffic_control::features::kTrafficControl)) {
    return;
  }
  auto handler =
      std::make_unique<traffic_control::TrafficControlSettingsHandler>(
          user_prefs::UserPrefs::Get(
              web_ui()->GetWebContents()->GetBrowserContext()));
  MakeOwnedReceiver(std::move(handler), std::move(pending_receiver));
}
#endif  // BUILDFLAG(ENABLE_TRAFFIC_CONTROL)

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
void CruxSettingsUI::BindInterface(
    mojo::PendingReceiver<email_aliases::mojom::EmailAliasesService> receiver) {
  auto* profile = Profile::FromWebUI(web_ui());
  email_aliases::EmailAliasesServiceFactory::BindForProfile(
      profile, std::move(receiver));
}

void CruxSettingsUI::BindInterface(
    mojo::PendingReceiver<email_aliases::mojom::EmailAliasesMetrics> receiver) {
  auto* profile = Profile::FromWebUI(web_ui());
  auto* service =
      email_aliases::EmailAliasesServiceFactory::GetServiceForProfile(profile);
  if (service) {
    service->metrics().BindInterface(std::move(receiver));
  }
}
#endif  // BUILDFLAG(ENABLE_EMAIL_ALIASES)

void CruxSettingsUI::BindInterface(
    mojo::PendingReceiver<crux_origin::mojom::CruxOriginSettingsHandler>
        receiver) {
  auto* profile = Profile::FromWebUI(web_ui());
  auto* crux_origin_service =
      crux_origin::CruxOriginServiceFactory::GetForProfile(profile);
  // Service may be null for Guest profiles
  if (crux_origin_service) {
    auto handler =
        std::make_unique<crux_origin::CruxOriginSettingsHandlerImpl>(
            crux_origin_service);
    MakeOwnedReceiver(std::move(handler), std::move(receiver));
  }
}
