// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "chrome/browser/ui/webui/side_panel/customize_chrome/customize_chrome_page_handler.h"

#include "chrome/browser/ui/webui/side_panel/customize_chrome/customize_chrome_ui.h"

#define CustomizeChromePageHandler CustomizeChromePageHandler_Chromium

#include <chrome/browser/ui/webui/side_panel/customize_chrome/customize_chrome_page_handler.cc>

#undef CustomizeChromePageHandler

CustomizeChromePageHandler::CustomizeChromePageHandler(
    mojo::PendingReceiver<side_panel::mojom::CustomizeChromePageHandler>
        pending_page_handler,
    mojo::PendingRemote<side_panel::mojom::CustomizeChromePage> pending_page,
    NtpCustomBackgroundService* ntp_custom_background_service,
    content::WebContents* web_contents,
    const std::vector<ntp::ModuleIdDetail> module_id_details,
    std::optional<base::RepeatingCallback<void(const GURL&)>> open_url_callback)
    : CustomizeChromePageHandler_Chromium(std::move(pending_page_handler),
                                          std::move(pending_page),
                                          ntp_custom_background_service,
                                          web_contents,
                                          module_id_details,
                                          open_url_callback) {}

CustomizeChromePageHandler::~CustomizeChromePageHandler() = default;

void CustomizeChromePageHandler::ClosePanel() {
  CHECK(customize_chrome_ui_)
      << "CustomizeChromeUI must be set on its creation.";
  auto close_panel = customize_chrome_ui_->close_panel_callback();
  CHECK(close_panel);
  close_panel.Run();
}

// Crux has no darker theme; the mojo interface keeps the calls.
void CustomizeChromePageHandler::GetUseDarkerTheme(
    GetUseDarkerThemeCallback callback) {
  std::move(callback).Run(false);
}

void CustomizeChromePageHandler::SetUseDarkerTheme(bool use_darker_theme) {}
