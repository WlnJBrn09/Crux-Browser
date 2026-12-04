/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/crux_settings_ui.h"

#include <memory>
#include <string>
#include <utility>

#include "base/feature_list.h"
#include "crux/browser/resources/settings/grit/crux_settings_resources.h"
#include "crux/browser/resources/settings/grit/crux_settings_resources_map.h"
#include "crux/browser/shell_integrations/buildflags/buildflags.h"
#include "crux/browser/ui/commands/accelerator_service_factory.h"
#include "crux/browser/ui/page_info/features.h"
#include "crux/browser/ui/webui/settings/crux_adblock_handler.h"
#include "crux/browser/ui/webui/settings/crux_appearance_handler.h"
#include "crux/browser/ui/webui/settings/crux_default_extensions_handler.h"
#include "crux/browser/ui/webui/settings/crux_privacy_handler.h"
#include "crux/browser/ui/webui/settings/crux_profiles_handler.h"
#include "crux/browser/ui/webui/settings/default_crux_shields_handler.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/commander/common/features.h"
#include "crux/components/commands/common/commands.mojom.h"
#include "crux/components/commands/common/features.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/version_info/version_info.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/tabs/features.h"
#include "chrome/browser/ui/webui/settings/metrics_reporting_handler.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_ui_data_source.h"
#include "content/public/common/content_features.h"
#include "extensions/buildflags/buildflags.h"
#include "net/base/features.h"

#if BUILDFLAG(ENABLE_PIN_SHORTCUT)
#include "crux/browser/ui/webui/settings/pin_shortcut_handler.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/common/features.h"
#include "crux/components/speedreader/speedreader_pref_names.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
#include "crux/components/playlist/core/common/features.h"
#include "crux/components/playlist/core/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS)
#include "crux/browser/ui/webui/settings/crux_extensions_manifest_v2_handler.h"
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

#if BUILDFLAG(ENABLE_PSST)
#include "crux/browser/crux_origin/crux_origin_service_factory.h"
#include "crux/components/crux_origin/crux_origin_service.h"
#include "crux/components/psst/core/common/features.h"
#include "components/policy/policy_constants.h"
#endif

CruxSettingsUI::CruxSettingsUI(content::WebUI* web_ui) : SettingsUI(web_ui) {
  web_ui->AddMessageHandler(
      std::make_unique<settings::MetricsReportingHandler>());
  web_ui->AddMessageHandler(std::make_unique<CruxPrivacyHandler>());
  web_ui->AddMessageHandler(std::make_unique<DefaultCruxShieldsHandler>());
  web_ui->AddMessageHandler(std::make_unique<CruxDefaultExtensionsHandler>());
  web_ui->AddMessageHandler(std::make_unique<CruxAppearanceHandler>());
  web_ui->AddMessageHandler(std::make_unique<CruxProfilesHandler>());
  web_ui->AddMessageHandler(std::make_unique<CruxAdBlockHandler>());
#if BUILDFLAG(ENABLE_EXTENSIONS)
  if (base::FeatureList::IsEnabled(
          extensions_mv2::features::kExtensionsManifestV2)) {
    web_ui->AddMessageHandler(
        std::make_unique<CruxExtensionsManifestV2Handler>());
  }
#endif
#if BUILDFLAG(ENABLE_PIN_SHORTCUT)
  web_ui->AddMessageHandler(std::make_unique<PinShortcutHandler>());
#endif
}

CruxSettingsUI::~CruxSettingsUI() = default;

// static
void CruxSettingsUI::AddResources(content::WebUIDataSource* html_source,
                                   Profile* profile) {
  html_source->AddResourcePaths(kCruxSettingsResources);

  html_source->AddString(
      "cruxProductVersion",
      version_info::GetCruxVersionWithoutChromiumMajorVersion());
  html_source->AddBoolean(
      "isIdleDetectionFeatureEnabled",
      base::FeatureList::IsEnabled(features::kIdleDetection));
#if BUILDFLAG(ENABLE_SPEEDREADER)
  html_source->AddBoolean(
      "isSpeedreaderAllowed",
      base::FeatureList::IsEnabled(
          speedreader::features::kSpeedreaderFeature) &&
          (profile->GetPrefs()->GetBoolean(speedreader::kSpeedreaderEnabled) ||
           !profile->GetPrefs()->IsManagedPreference(
               speedreader::kSpeedreaderEnabled)));
#endif
  html_source->AddBoolean("isForgetFirstPartyStorageFeatureEnabled",
                          base::FeatureList::IsEnabled(
                              net::features::kCruxForgetFirstPartyStorage));
  html_source->AddBoolean(
      "isBlockElementFeatureEnabled",
      base::FeatureList::IsEnabled(
          crux_shields::features::kCruxShieldsElementPicker));
  html_source->AddBoolean(
      "areShortcutsSupported",
      base::FeatureList::IsEnabled(commands::features::kCruxCommands));

  html_source->AddBoolean("shouldExposeElementsForTesting",
                          ShouldExposeElementsForTesting());

  html_source->AddBoolean("enable_extensions", BUILDFLAG(ENABLE_EXTENSIONS));

  html_source->AddBoolean("extensionsManifestV2Feature",
                          base::FeatureList::IsEnabled(
                              extensions_mv2::features::kExtensionsManifestV2));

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
  html_source->AddBoolean("isTreeTabsFlagEnabled",
                          base::FeatureList::IsEnabled(tabs::kCruxTreeTab));
  html_source->AddBoolean(
      "isScrollableHorizontalTabStripEnabled",
      base::FeatureList::IsEnabled(tabs::kCruxScrollableTabStrip));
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
