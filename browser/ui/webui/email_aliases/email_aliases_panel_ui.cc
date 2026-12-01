// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/email_aliases/email_aliases_panel_ui.h"

#include "base/check_deref.h"
#include "crux/browser/crux_account/crux_account_service_factory.h"
#include "crux/browser/email_aliases/email_aliases_service_factory.h"
#include "crux/browser/resources/settings/grit/crux_settings_resources.h"
#include "crux/components/crux_account/crux_account_service.h"
#include "crux/components/constants/webui_url_constants.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"
#include "components/grit/crux_components_resources.h"
#include "components/grit/crux_components_webui_strings.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_data_source.h"
#include "content/public/common/url_constants.h"
#include "services/network/public/mojom/content_security_policy.mojom.h"
#include "ui/webui/webui_util.h"

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/webui/email_aliases/theme_helper.h"
#endif

namespace {

constexpr webui::ResourcePath kEmailAliasesPanelResources[] = {
    {"email_aliases_panel.bundle.js",
     IDR_EMAIL_ALIASES_EMAIL_ALIASES_PANEL_BUNDLE_JS},
};

inline constexpr char kEmailAliasesPanelHost[] = "email-aliases.panel";

}  // namespace

EmailAliasesPanelUI::EmailAliasesPanelUI(content::WebUI* web_ui)
    : ConstrainedWebDialogUI(web_ui) {
  auto* profile = Profile::FromWebUI(web_ui);
  auto* source =
      content::WebUIDataSource::CreateAndAdd(profile, kEmailAliasesPanelHost);
  source->AddLocalizedStrings(webui::kEmailAliasesStrings);
  // Allow styled-components and theming in the Top Chrome panel.
  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::StyleSrc,
      "style-src 'self' 'unsafe-inline' chrome://resources chrome://theme;");
#if !BUILDFLAG(IS_ANDROID)
  email_aliases::AddWebUIThemeSource(profile);
#endif
  webui::SetupWebUIDataSource(source, kEmailAliasesPanelResources,
                              IDR_EMAIL_ALIASES_PANEL_HTML);
}

EmailAliasesPanelUI::~EmailAliasesPanelUI() = default;

WEB_UI_CONTROLLER_TYPE_IMPL(EmailAliasesPanelUI)

void EmailAliasesPanelUI::SetHandlerDelegate(
    email_aliases::mojom::EmailAliasesPanelHandler* delegate) {
  CHECK(!delegate_ && delegate);
  delegate_ = delegate;
}

void EmailAliasesPanelUI::BindInterface(
    mojo::PendingReceiver<email_aliases::mojom::EmailAliasesService> receiver) {
  auto* profile = Profile::FromWebUI(web_ui());
  email_aliases::EmailAliasesServiceFactory::BindForProfile(
      profile, std::move(receiver));
}

void EmailAliasesPanelUI::BindInterface(
    mojo::PendingReceiver<email_aliases::mojom::EmailAliasesPanelHandler>
        receiver) {
  panel_handler_.reset();
  panel_handler_.Bind(std::move(receiver));
}

void EmailAliasesPanelUI::BindInterface(
    mojo::PendingReceiver<crux_account::mojom::Authentication> receiver) {
  auto* profile = Profile::FromWebUI(web_ui());
  auto* crux_account_service =
      crux_account::CruxAccountServiceFactory::GetFor(profile);
  CHECK_DEREF(crux_account_service).BindInterface(std::move(receiver));
}

void EmailAliasesPanelUI::OnAliasCreated(const std::string& email) {
  if (delegate_) {
    delegate_->OnAliasCreated(email);
  }
}

void EmailAliasesPanelUI::OnManageAliases() {
  if (delegate_) {
    delegate_->OnManageAliases();
  }
}
void EmailAliasesPanelUI::OnCancelAliasCreation() {
  if (delegate_) {
    delegate_->OnCancelAliasCreation();
  }
}

EmailAliasesPanelUIConfig::EmailAliasesPanelUIConfig()
    : content::DefaultWebUIConfig<EmailAliasesPanelUI>(content::kChromeUIScheme,
                                                       kEmailAliasesPanelHost) {
}
