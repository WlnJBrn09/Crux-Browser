// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_RECAP_CRUX_RECAP_UI_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_RECAP_CRUX_RECAP_UI_H_

#include "crux/components/crux_recap/common/webui_constants.h"
#include "content/public/browser/web_ui_controller.h"
#include "content/public/browser/webui_config.h"
#include "content/public/common/url_constants.h"

namespace content {
class BrowserContext;
class WebUI;
}  // namespace content

// crux://recap: a shareable summary of the profile's lifetime Shields stats.
class CruxRecapUI : public content::WebUIController {
 public:
  explicit CruxRecapUI(content::WebUI* web_ui);
  ~CruxRecapUI() override;

  CruxRecapUI(const CruxRecapUI&) = delete;
  CruxRecapUI& operator=(const CruxRecapUI&) = delete;

  WEB_UI_CONTROLLER_TYPE_DECL();
};

class CruxRecapUIConfig : public content::DefaultWebUIConfig<CruxRecapUI> {
 public:
  CruxRecapUIConfig()
      : DefaultWebUIConfig(content::kChromeUIScheme, kCruxRecapHost) {}

  bool IsWebUIEnabled(content::BrowserContext* browser_context) override;
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_RECAP_CRUX_RECAP_UI_H_
