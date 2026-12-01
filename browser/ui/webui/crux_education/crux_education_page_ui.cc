// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// based on //chrome/browser/ui/webui/whats_new/whats_new_ui.cc

#include "crux/browser/ui/webui/crux_education/crux_education_page_ui.h"

#include <string>
#include <utility>
#include <vector>

#include "base/check.h"
#include "crux/browser/ui/webui/crux_browser_command/crux_browser_command_handler.h"
#include "crux/browser/ui/webui/crux_education/crux_education_handler.h"
#include "crux/browser/ui/webui/crux_education/crux_education_page_delegate_desktop.h"
#include "crux/browser/ui/webui/crux_webui_source.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_education/education_urls.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/grit/crux_education_resources.h"
#include "crux/grit/crux_education_resources_map.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/grit/branded_strings.h"
#include "chrome/grit/generated_resources.h"
#include "components/grit/crux_components_strings.h"
#include "components/tabs/public/tab_interface.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_data_source.h"
#include "services/network/public/mojom/content_security_policy.mojom.h"
#include "ui/webui/webui_util.h"

namespace {

void CreateAndAddWhatsNewUIHtmlSource(content::WebUI* web_ui,
                                      Profile* profile) {
  content::WebUIDataSource* source =
      content::WebUIDataSource::CreateAndAdd(profile, kCruxGettingStartedHost);
  webui::SetupWebUIDataSource(
      source, base::span<const webui::ResourcePath>(kCruxEducationResources),
      IDR_CRUX_EDUCATION_CRUX_EDUCATION_HTML);

  AddBackgroundColorToSource(source, web_ui->GetWebContents());

  static constexpr webui::LocalizedString kStrings[] = {
      {"title", IDS_WELCOME_HEADER}};
  source->AddLocalizedStrings(kStrings);

  // Allow embedding of iframe content from allowed domains.
  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::ChildSrc,
      "child-src chrome://webui-test https://browser-education.brave.com;");
}

}  // namespace

CruxEducationPageUI::CruxEducationPageUI(content::WebUI* web_ui,
                                           const GURL& url)
    : ui::MojoWebUIController(web_ui, /*enable_chrome_send=*/true),
      page_factory_receiver_(this),
      browser_command_factory_receiver_(this),
      profile_(Profile::FromWebUI(web_ui)) {
  CreateAndAddWhatsNewUIHtmlSource(web_ui, profile_);
}

WEB_UI_CONTROLLER_TYPE_IMPL(CruxEducationPageUI)

void CruxEducationPageUI::BindInterface(
    mojo::PendingReceiver<crux_education::mojom::PageHandlerFactory>
        receiver) {
  page_factory_receiver_.reset();
  page_factory_receiver_.Bind(std::move(receiver));
}

void CruxEducationPageUI::CreatePageHandler(
    mojo::PendingRemote<crux_education::mojom::Page> page,
    mojo::PendingReceiver<crux_education::mojom::PageHandler> receiver) {
  DCHECK(page);

  auto* web_contents = web_ui()->GetWebContents();
  auto education_page_type = crux_education::EducationPageTypeFromBrowserURL(
      web_contents->GetVisibleURL());

  page_handler_ = std::make_unique<CruxEducationHandler>(
      std::move(receiver), std::move(page), *education_page_type);
}

void CruxEducationPageUI::BindInterface(
    mojo::PendingReceiver<CruxBrowserCommandHandlerFactory> pending_receiver) {
  if (browser_command_factory_receiver_.is_bound()) {
    browser_command_factory_receiver_.reset();
  }
  browser_command_factory_receiver_.Bind(std::move(pending_receiver));
}

void CruxEducationPageUI::CreateBrowserCommandHandler(
    mojo::PendingReceiver<
        crux_browser_command::mojom::CruxBrowserCommandHandler>
        pending_handler) {
  std::vector<crux_browser_command::mojom::Command> supported_commands = {};

  supported_commands.insert(
      supported_commands.end(),
      {
          crux_browser_command::mojom::Command::kOpenRewardsOnboarding,
#if BUILDFLAG(ENABLE_CRUX_WALLET)
          crux_browser_command::mojom::Command::kOpenWalletOnboarding,
#endif
          crux_browser_command::mojom::Command::kOpenVPNOnboarding,
#if BUILDFLAG(ENABLE_AI_CHAT)
          crux_browser_command::mojom::Command::kOpenAIChat,
#endif
      });

  auto* web_contents = web_ui()->GetWebContents();
  auto* tab = tabs::TabInterface::GetFromContents(web_contents);
  CHECK(tab);

  command_handler_ = std::make_unique<CruxBrowserCommandHandler>(
      std::move(pending_handler), profile_, supported_commands,
      std::make_unique<crux_education::CruxEducationPageDelegateDesktop>(
          *tab->GetBrowserWindowInterface()));
}

CruxEducationPageUI::~CruxEducationPageUI() = default;
