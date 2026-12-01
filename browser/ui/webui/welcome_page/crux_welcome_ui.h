/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_WELCOME_PAGE_CRUX_WELCOME_UI_H_
#define CRUX_BROWSER_UI_WEBUI_WELCOME_PAGE_CRUX_WELCOME_UI_H_

#include <string>

#include "content/public/browser/web_ui_controller.h"

class CruxWelcomeUI : public content::WebUIController {
 public:
  CruxWelcomeUI(content::WebUI* web_ui, std::string_view host);
  ~CruxWelcomeUI() override;
  CruxWelcomeUI(const CruxWelcomeUI&) = delete;
  CruxWelcomeUI& operator=(const CruxWelcomeUI&) = delete;
};

#endif  // CRUX_BROWSER_UI_WEBUI_WELCOME_PAGE_CRUX_WELCOME_UI_H_
