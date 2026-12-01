// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_NEWS_CRUX_NEWS_UI_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_NEWS_CRUX_NEWS_UI_H_

#include <string_view>

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_news/common/crux_news.mojom-forward.h"
#include "chrome/browser/ui/webui/top_chrome/top_chrome_webui_config.h"
#include "chrome/browser/ui/webui/top_chrome/untrusted_top_chrome_web_ui_controller.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"

namespace crux_news {
class CruxNewsController;
}

namespace content {
class BrowserContext;
class WebUI;
}  // namespace content

// Hosts the Crux News side panel at chrome-untrusted://news.
class CruxNewsUI : public UntrustedTopChromeWebUIController {
 public:
  explicit CruxNewsUI(content::WebUI* web_ui);
  CruxNewsUI(const CruxNewsUI&) = delete;
  CruxNewsUI& operator=(const CruxNewsUI&) = delete;
  ~CruxNewsUI() override;

  void BindInterface(
      mojo::PendingReceiver<crux_news::mojom::CruxNewsController> receiver);

  static constexpr std::string_view GetWebUIName() { return "CruxNewsPanel"; }

 private:
  WEB_UI_CONTROLLER_TYPE_DECL();
};

class CruxNewsUIConfig : public DefaultTopChromeWebUIConfig<CruxNewsUI> {
 public:
  CruxNewsUIConfig();

  // DefaultTopChromeWebUIConfig:
  bool IsWebUIEnabled(content::BrowserContext* browser_context) override;
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_NEWS_CRUX_NEWS_UI_H_
