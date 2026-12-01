// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// based on //chrome/browser/ui/webui/whats_new/whats_new_ui.h

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_EDUCATION_CRUX_EDUCATION_PAGE_UI_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_EDUCATION_CRUX_EDUCATION_PAGE_UI_H_

#include <memory>

#include "crux/browser/ui/webui/crux_browser_command/crux_browser_command_handler.h"
#include "crux/browser/ui/webui/crux_education/crux_education.mojom.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/ui/webui/resources/js/crux_browser_command/crux_browser_command.mojom.h"
#include "content/public/browser/webui_config.h"
#include "content/public/common/url_constants.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "ui/webui/mojo_web_ui_controller.h"
#include "url/gurl.h"

namespace content {
class WebUI;
}

class CruxEducationHandler;
class CruxEducationPageUI;

class CruxEducationPageUIConfig
    : public content::DefaultWebUIConfig<CruxEducationPageUI> {
 public:
  CruxEducationPageUIConfig()
      : DefaultWebUIConfig(content::kChromeUIScheme, kCruxGettingStartedHost) {
  }
};

// The Web UI controller for the Crux product education page, which displays
// production education website content in an iframe.
class CruxEducationPageUI
    : public ui::MojoWebUIController,
      public crux_browser_command::mojom::CruxBrowserCommandHandlerFactory,
      public crux_education::mojom::PageHandlerFactory {
 public:
  CruxEducationPageUI(content::WebUI* web_ui, const GURL& url);
  ~CruxEducationPageUI() override;

  // Instantiates the implementor of the
  // crux_education::mojom::PageHandlerFactory mojo interface.
  void BindInterface(
      mojo::PendingReceiver<crux_education::mojom::PageHandlerFactory>
          receiver);

  // Instantiates the implementor of the
  // browser_command::mojom::CruxBrowserCommandHandler mojo interface.
  void BindInterface(
      mojo::PendingReceiver<
          crux_browser_command::mojom::CruxBrowserCommandHandlerFactory>
          pending_receiver);

  CruxEducationPageUI(const CruxEducationPageUI&) = delete;
  CruxEducationPageUI& operator=(const CruxEducationPageUI&) = delete;

 private:
  // crux_education::mojom::PageHandlerFactory:
  void CreatePageHandler(
      mojo::PendingRemote<crux_education::mojom::Page> page,
      mojo::PendingReceiver<crux_education::mojom::PageHandler> receiver)
      override;

  std::unique_ptr<CruxEducationHandler> page_handler_;
  mojo::Receiver<crux_education::mojom::PageHandlerFactory>
      page_factory_receiver_{this};

  // crux_browser_command::mojom::CruxBrowserCommandHandlerFactory:
  void CreateBrowserCommandHandler(
      mojo::PendingReceiver<
          crux_browser_command::mojom::CruxBrowserCommandHandler> handler)
      override;

  std::unique_ptr<CruxBrowserCommandHandler> command_handler_;
  mojo::Receiver<
      crux_browser_command::mojom::CruxBrowserCommandHandlerFactory>
      browser_command_factory_receiver_;
  raw_ptr<Profile> profile_;

  WEB_UI_CONTROLLER_TYPE_DECL();
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_EDUCATION_CRUX_EDUCATION_PAGE_UI_H_
