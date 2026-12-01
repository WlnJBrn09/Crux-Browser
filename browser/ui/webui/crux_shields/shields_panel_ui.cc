// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/crux_shields/shields_panel_ui.h"

#include <utility>

#include "base/check.h"
#include "base/feature_list.h"
#include "crux/browser/crux_shields/crux_shields_settings_service_factory.h"
#include "crux/browser/ui/webui/crux_webui_source.h"
#include "crux/components/crux_shields/core/browser/crux_shields_settings_service.h"
#include "crux/components/crux_shields/core/browser/crux_shields_utils.h"
#include "crux/components/crux_shields/core/common/crux_shield_localized_strings.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_shields/resources/panel/grit/crux_shields_panel_generated_map.h"
#include "crux/components/crux_shields/resources/panel_new/grit/crux_shields_panel_new_generated_map.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/components/webcompat/core/common/features.h"
#include "chrome/browser/favicon/favicon_service_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/webui/favicon_source.h"
#include "chrome/browser/ui/webui/theme_source.h"
#include "chrome/browser/ui/webui/webui_embedding_context.h"
#include "components/favicon_base/favicon_url_parser.h"
#include "components/grit/crux_components_resources.h"
#include "components/grit/crux_components_webui_strings.h"
#include "components/prefs/pref_service.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_data_source.h"
#include "content/public/common/url_constants.h"
#include "net/base/features.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/webui/webui_util.h"

// Cache active Browser instance's TabStripModel to give
// to ShieldsPanelDataHandler when this is created because
// CreatePanelHandler() is run in async.
ShieldsPanelUI::ShieldsPanelUI(content::WebUI* web_ui)
    : TopChromeWebUIController(web_ui, true),
      profile_(Profile::FromWebUI(web_ui)) {
  content::WebUIDataSource* source = content::WebUIDataSource::CreateAndAdd(
      web_ui->GetWebContents()->GetBrowserContext(), kShieldsPanelHost);

  for (const auto& str : crux_shields::kLocalizedStrings) {
    std::u16string l10n_str = l10n_util::GetStringUTF16(str.id);
    source->AddString(str.name, l10n_str);
  }

  source->AddBoolean("isAdvancedViewEnabled", profile_->GetPrefs()->GetBoolean(
                                                  kShieldsAdvancedViewEnabled));

  source->AddBoolean(
      "isHttpsByDefaultEnabled",
      base::FeatureList::IsEnabled(net::features::kCruxHttpsByDefault));

  source->AddBoolean(
      "showStrictFingerprintingMode",
      base::FeatureList::IsEnabled(
          crux_shields::features::kCruxShowStrictFingerprintingMode));

  source->AddBoolean("isTorProfile", profile_->IsTor());

  source->AddBoolean("isCruxForgetFirstPartyStorageFeatureEnabled",
                     base::FeatureList::IsEnabled(
                         net::features::kCruxForgetFirstPartyStorage));

  source->AddBoolean(
      "isWebcompatExceptionsServiceEnabled",
      base::FeatureList::IsEnabled(
          webcompat::features::kCruxWebcompatExceptionsService));

  content::URLDataSource::Add(
      profile_, std::make_unique<FaviconSource>(
                    profile_, chrome::FaviconUrlFormat::kFavicon2));
  content::URLDataSource::Add(profile_,
                              std::make_unique<ThemeSource>(profile_));

  if (base::FeatureList::IsEnabled(
          crux_shields::features::kShowUpdatedShieldsPanel)) {
    source->AddLocalizedStrings(webui::kCruxShieldsStrings);
    webui::SetupWebUIDataSource(source, kCruxShieldsPanelNewGenerated,
                                IDR_SHIELDS_PANEL_NEW_HTML);
  } else {
    webui::SetupWebUIDataSource(source, kCruxShieldsPanelGenerated,
                                IDR_SHIELDS_PANEL_HTML);
  }

  AddBackgroundColorToSource(source, web_ui->GetWebContents());
}

ShieldsPanelUI::~ShieldsPanelUI() = default;

WEB_UI_CONTROLLER_TYPE_IMPL(ShieldsPanelUI)

void ShieldsPanelUI::BindInterface(
    mojo::PendingReceiver<crux_shields::mojom::PanelHandlerFactory> receiver) {
  panel_factory_receiver_.reset();
  panel_factory_receiver_.Bind(std::move(receiver));
}

void ShieldsPanelUI::CreatePanelHandler(
    mojo::PendingReceiver<crux_shields::mojom::PanelHandler> panel_receiver,
    mojo::PendingReceiver<crux_shields::mojom::DataHandler>
        data_handler_receiver) {
  auto* profile = Profile::FromWebUI(web_ui());
  CHECK(profile);
  panel_handler_ = std::make_unique<ShieldsPanelHandler>(
      std::move(panel_receiver), this, profile);
  auto* browser = webui::GetBrowserWindowInterface(web_ui()->GetWebContents());
  CHECK(browser);
  auto* favicon_service = FaviconServiceFactory::GetForProfile(
      profile, ServiceAccessType::EXPLICIT_ACCESS);
  auto* crux_shields_settings =
      CruxShieldsSettingsServiceFactory::GetForProfile(profile);
  CHECK(crux_shields_settings);
  data_handler_ = std::make_unique<ShieldsPanelDataHandler>(
      std::move(data_handler_receiver), this, browser->GetTabStripModel(),
      favicon_service, *crux_shields_settings);
}

ShieldsPanelUIConfig::ShieldsPanelUIConfig()
    : DefaultTopChromeWebUIConfig(content::kChromeUIScheme, kShieldsPanelHost) {
}

bool ShieldsPanelUIConfig::IsWebUIEnabled(
    content::BrowserContext* browser_context) {
  return true;
}

bool ShieldsPanelUIConfig::ShouldAutoResizeHost() {
  return true;
}
