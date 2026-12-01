/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_INTERNALS_UI_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_INTERNALS_UI_H_

#include <string>

#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "content/public/browser/web_ui_controller.h"

static_assert(BUILDFLAG(ENABLE_CRUX_REWARDS));

class CruxRewardsInternalsUI : public content::WebUIController {
 public:
  CruxRewardsInternalsUI(content::WebUI* web_ui, std::string_view host);
  ~CruxRewardsInternalsUI() override;
  CruxRewardsInternalsUI(const CruxRewardsInternalsUI&) = delete;
  CruxRewardsInternalsUI& operator=(const CruxRewardsInternalsUI&) = delete;
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_INTERNALS_UI_H_
