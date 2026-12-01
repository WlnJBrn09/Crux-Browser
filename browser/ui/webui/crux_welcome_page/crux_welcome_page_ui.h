// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_WELCOME_PAGE_CRUX_WELCOME_PAGE_UI_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_WELCOME_PAGE_CRUX_WELCOME_PAGE_UI_H_

#include <memory>

#include "crux/browser/ui/webui/crux_welcome_page/crux_welcome_page.mojom-forward.h"
#include "content/public/browser/webui_config.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "ui/webui/mojo_web_ui_controller.h"
#include "ui/webui/resources/cr_components/theme_color_picker/theme_color_picker.mojom.h"

class ThemeColorPickerHandler;

namespace crux_welcome_page {
class WelcomePageHandler;
}  // namespace crux_welcome_page

// The Web UI controller for the Crux welcome page.
class CruxWelcomePageUI
    : public ui::MojoWebUIController,
      public theme_color_picker::mojom::ThemeColorPickerHandlerFactory {
 public:
  explicit CruxWelcomePageUI(content::WebUI* web_ui);
  ~CruxWelcomePageUI() override;

  CruxWelcomePageUI(const CruxWelcomePageUI&) = delete;
  CruxWelcomePageUI& operator=(const CruxWelcomePageUI&) = delete;

  void BindInterface(
      mojo::PendingReceiver<crux_welcome_page::mojom::WelcomePageHandler>
          receiver);

  void BindInterface(
      mojo::PendingReceiver<
          theme_color_picker::mojom::ThemeColorPickerHandlerFactory> receiver);

 private:
  // theme_color_picker::mojom::ThemeColorPickerHandlerFactory:
  void CreateThemeColorPickerHandler(
      mojo::PendingRemote<theme_color_picker::mojom::ThemeColorPickerClient>
          client,
      mojo::PendingReceiver<theme_color_picker::mojom::ThemeColorPickerHandler>
          handler) override;

  std::unique_ptr<crux_welcome_page::WelcomePageHandler> page_handler_;

  std::unique_ptr<ThemeColorPickerHandler> theme_color_picker_handler_;
  mojo::Receiver<theme_color_picker::mojom::ThemeColorPickerHandlerFactory>
      theme_color_picker_handler_factory_receiver_{this};

  WEB_UI_CONTROLLER_TYPE_DECL();
};

class CruxWelcomePageUIConfig
    : public content::DefaultWebUIConfig<CruxWelcomePageUI> {
 public:
  CruxWelcomePageUIConfig();

  // WebUIConfig:
  bool IsWebUIEnabled(content::BrowserContext* browser_context) override;
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_WELCOME_PAGE_CRUX_WELCOME_PAGE_UI_H_
