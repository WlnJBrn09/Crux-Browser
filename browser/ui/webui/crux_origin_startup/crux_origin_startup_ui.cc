/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/crux_origin_startup/crux_origin_startup_ui.h"

#include <utility>

#include "crux/browser/resources/crux_origin_startup/grit/crux_origin_startup_generated_map.h"
#include "crux/browser/resources/crux_origin_startup/grit/crux_origin_startup_static_resources.h"
#include "crux/browser/resources/crux_origin_startup/grit/crux_origin_startup_static_resources_map.h"
#include "crux/browser/skus/skus_service_factory.h"
#include "crux/browser/ui/webui/crux_origin_startup/crux_origin_startup_handler.h"
#include "build/build_config.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "components/grit/crux_components_webui_strings.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_data_source.h"
#include "services/network/public/mojom/content_security_policy.mojom.h"
#include "ui/webui/webui_util.h"

namespace {

void CreateAndAddDataSource(content::WebUI* web_ui, Profile* profile) {
  content::WebUIDataSource* source =
      content::WebUIDataSource::CreateAndAdd(profile, kCruxOriginStartupHost);
  webui::SetupWebUIDataSource(
      source, kCruxOriginStartupGenerated,
      IDR_CRUX_ORIGIN_STARTUP_STATIC_CRUX_ORIGIN_STARTUP_HTML);
  source->AddResourcePaths(kCruxOriginStartupStaticResources);

  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::ImgSrc, "img-src 'self';");

  source->AddLocalizedStrings(webui::kCruxOriginStartupStrings);

  // Linux free tier: allow proceeding without a purchase on Linux.
#if BUILDFLAG(IS_LINUX)
  source->AddBoolean("isLinuxFreeEligible", true);
#else
  source->AddBoolean("isLinuxFreeEligible", false);
#endif
}

}  // namespace

CruxOriginStartupUI::CruxOriginStartupUI(content::WebUI* web_ui)
    : ui::MojoWebUIController(web_ui) {
  auto* profile = Profile::FromWebUI(web_ui);
  CreateAndAddDataSource(web_ui, profile);
}

CruxOriginStartupUI::~CruxOriginStartupUI() = default;

void CruxOriginStartupUI::BindInterface(
    mojo::PendingReceiver<crux_origin::mojom::CruxOriginStartupHandler>
        receiver) {
  if (handler_) {
    handler_->BindInterface(std::move(receiver));
  } else {
    // Store the receiver to bind later when the handler is created.
    pending_receiver_ = std::move(receiver);
  }
}

void CruxOriginStartupUI::SetCallbacks(
    content::BrowserContext* sku_browser_context,
    OpenBuyWindowCallback open_buy_window_callback,
    CloseDialogCallback close_dialog_callback) {
  CreateHandler(sku_browser_context, std::move(open_buy_window_callback),
                std::move(close_dialog_callback));
}

void CruxOriginStartupUI::CreateHandler(
    content::BrowserContext* sku_browser_context,
    OpenBuyWindowCallback open_buy_window_callback,
    CloseDialogCallback close_dialog_callback) {
  // Use the regular profile's browser context for SKU service if available,
  // otherwise fall back to the WebUI's context (system profile).
  auto* browser_context = sku_browser_context
                              ? sku_browser_context
                              : web_ui()->GetWebContents()->GetBrowserContext();
  auto* local_state = g_browser_process->local_state();

  auto skus_getter = base::BindRepeating(
      &skus::SkusServiceFactory::GetForContext, browser_context);
  handler_ = std::make_unique<CruxOriginStartupHandler>(
      std::move(skus_getter), local_state, std::move(open_buy_window_callback),
      std::move(close_dialog_callback));

  if (pending_receiver_.is_valid()) {
    handler_->BindInterface(std::move(pending_receiver_));
  }
}

WEB_UI_CONTROLLER_TYPE_IMPL(CruxOriginStartupUI)
