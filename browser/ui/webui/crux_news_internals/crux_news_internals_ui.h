// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_NEWS_INTERNALS_CRUX_NEWS_INTERNALS_UI_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_NEWS_INTERNALS_CRUX_NEWS_INTERNALS_UI_H_

#include <string>

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_news/common/crux_news.mojom-forward.h"
#include "content/public/browser/web_ui_controller.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"

namespace crux_news {
class CruxNewsController;
}

class CruxNewsInternalsUI : public content::WebUIController {
 public:
  explicit CruxNewsInternalsUI(content::WebUI* web_ui,
                                std::string_view host,
                                crux_news::CruxNewsController* controller);
  CruxNewsInternalsUI(const CruxNewsInternalsUI&) = delete;
  CruxNewsInternalsUI& operator=(const CruxNewsInternalsUI&) = delete;
  ~CruxNewsInternalsUI() override;

  void BindInterface(
      mojo::PendingReceiver<crux_news::mojom::CruxNewsController> receiver);
  void BindInterface(
      mojo::PendingReceiver<crux_news::mojom::CruxNewsInternals> receiver);

 private:
  raw_ptr<crux_news::CruxNewsController> controller_ = nullptr;
  WEB_UI_CONTROLLER_TYPE_DECL();
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_NEWS_INTERNALS_CRUX_NEWS_INTERNALS_UI_H_
