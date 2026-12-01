/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_ADBLOCK_UI_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_ADBLOCK_UI_H_

#include "crux/components/constants/webui_url_constants.h"
#include "content/public/browser/web_ui_controller.h"
#include "content/public/browser/webui_config.h"
#include "content/public/common/url_constants.h"

class CruxAdblockUI;

class CruxAdblockUIConfig
    : public content::DefaultWebUIConfig<CruxAdblockUI> {
 public:
  CruxAdblockUIConfig()
      : DefaultWebUIConfig(content::kChromeUIScheme, kAdblockHost) {}
};

class CruxAdblockUI : public content::WebUIController {
 public:
  explicit CruxAdblockUI(content::WebUI* web_ui);
  ~CruxAdblockUI() override;
  CruxAdblockUI(const CruxAdblockUI&) = delete;
  CruxAdblockUI& operator=(const CruxAdblockUI&) = delete;
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_ADBLOCK_UI_H_
