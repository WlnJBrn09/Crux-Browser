// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/crux_news/crux_news_ui.h"

#include <utility>

#include "base/feature_list.h"
#include "crux/browser/crux_news/crux_news_controller_factory.h"
#include "crux/browser/ui/webui/crux_sanitized_image_source.h"
#include "crux/components/crux_news/browser/crux_news_controller.h"
#include "crux/components/crux_news/browser/resources/grit/crux_news_sidebar_generated_map.h"
#include "crux/components/crux_news/common/features.h"
#include "crux/components/constants/webui_url_constants.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/webui/theme_source.h"
#include "components/grit/crux_components_resources.h"
#include "components/grit/crux_components_webui_strings.h"
#include "content/public/browser/url_data_source.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_data_source.h"
#include "content/public/common/bindings_policy.h"
#include "content/public/common/url_constants.h"
#include "services/network/public/mojom/content_security_policy.mojom.h"
#include "ui/webui/webui_util.h"

CruxNewsUI::CruxNewsUI(content::WebUI* web_ui)
    : UntrustedTopChromeWebUIController(web_ui) {
  // UntrustedTopChromeWebUIController clears all bindings; re-enable Mojo so
  // the page can talk to the CruxNewsController over the interface broker.
  web_ui->SetBindings(
      content::BindingsPolicySet({content::BindingsPolicyValue::kMojoWebUi}));

  auto* browser_context = web_ui->GetWebContents()->GetBrowserContext();
  content::WebUIDataSource* source =
      content::WebUIDataSource::CreateAndAdd(browser_context, kCruxNewsURL);
  webui::SetupWebUIDataSource(source, kCruxNewsSidebarGenerated,
                              IDR_CRUX_NEWS_PANEL_HTML);
  source->AddLocalizedStrings(webui::kCruxNewsStrings);
  source->AddBoolean(
      "featureFlagCruxNewsFeedV2Enabled",
      base::FeatureList::IsEnabled(crux_news::features::kCruxNewsFeedUpdate));
  source->AddBoolean("featureFlagSearchWidget", false);

  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::ImgSrc,
      "img-src chrome-untrusted://resources chrome-untrusted://crux-image "
      "blob: 'self';");
  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::StyleSrc,
      "style-src chrome-untrusted://resources chrome-untrusted://theme 'self' "
      "'unsafe-inline';");
  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::FontSrc,
      "font-src chrome-untrusted://resources 'self';");
  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::ScriptSrc,
      "script-src chrome-untrusted://resources 'self';");

  auto* profile = Profile::FromBrowserContext(browser_context);
  content::URLDataSource::Add(profile,
                              std::make_unique<CruxSanitizedImageSource>(
                                  profile, /*serve_untrusted=*/true));
  content::URLDataSource::Add(profile, std::make_unique<ThemeSource>(
                                           profile, /*serve_untrusted=*/true));
}

CruxNewsUI::~CruxNewsUI() = default;

WEB_UI_CONTROLLER_TYPE_IMPL(CruxNewsUI)

void CruxNewsUI::BindInterface(
    mojo::PendingReceiver<crux_news::mojom::CruxNewsController> receiver) {
  auto* controller =
      crux_news::CruxNewsControllerFactory::GetForBrowserContext(
          web_ui()->GetWebContents()->GetBrowserContext());
  if (!controller) {
    return;
  }
  controller->Bind(std::move(receiver));
}

CruxNewsUIConfig::CruxNewsUIConfig()
    : DefaultTopChromeWebUIConfig(content::kChromeUIUntrustedScheme,
                                  kCruxNewsHost) {}

bool CruxNewsUIConfig::IsWebUIEnabled(
    content::BrowserContext* browser_context) {
  return base::FeatureList::IsEnabled(crux_news::features::kCruxNewsSidebar);
}
