// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/crux_news_internals/crux_news_internals_ui.h"

#include <string>
#include <utility>

#include "base/check.h"
#include "crux/browser/ui/webui/crux_webui_source.h"
#include "crux/components/crux_news/browser/crux_news_controller.h"
#include "crux/components/crux_news/browser/resources/grit/crux_news_internals_generated_map.h"
#include "crux/components/crux_news/common/crux_news.mojom.h"
#include "components/grit/crux_components_resources.h"

CruxNewsInternalsUI::CruxNewsInternalsUI(
    content::WebUI* web_ui,
    std::string_view host,
    crux_news::CruxNewsController* controller)
    : content::WebUIController(web_ui), controller_(controller) {
  auto* source =
      CreateAndAddWebUIDataSource(web_ui, host, kCruxNewsInternalsGenerated,
                                  IDR_CRUX_NEWS_INTERNALS_HTML);
  DCHECK(source);
}

CruxNewsInternalsUI::~CruxNewsInternalsUI() = default;
WEB_UI_CONTROLLER_TYPE_IMPL(CruxNewsInternalsUI)

void CruxNewsInternalsUI::BindInterface(
    mojo::PendingReceiver<crux_news::mojom::CruxNewsController> receiver) {
  if (!controller_) {
    return;
  }

  controller_->Bind(std::move(receiver));
}

void CruxNewsInternalsUI::BindInterface(
    mojo::PendingReceiver<crux_news::mojom::CruxNewsInternals> receiver) {
  if (!controller_) {
    return;
  }

  controller_->Bind(std::move(receiver));
}
