/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_PAGE_TOP_UI_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_PAGE_TOP_UI_H_

#include <memory>
#include <string>

#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/mojom/rewards_page.mojom.h"
#include "chrome/browser/ui/webui/top_chrome/top_chrome_web_ui_controller.h"
#include "chrome/browser/ui/webui/top_chrome/top_chrome_webui_config.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"

static_assert(BUILDFLAG(ENABLE_CRUX_REWARDS));

namespace content {
class BrowserContext;
}

namespace crux_rewards {

// The WebUI controller for the Rewards page when embedded in the Rewards panel.
class RewardsPageTopUI : public TopChromeWebUIController {
 public:
  explicit RewardsPageTopUI(content::WebUI* web_ui);
  ~RewardsPageTopUI() override;

  void BindInterface(mojo::PendingReceiver<mojom::RewardsPageHandler> receiver);

  static constexpr std::string_view GetWebUIName() { return "RewardsPanel"; }

 private:
  std::unique_ptr<mojom::RewardsPageHandler> handler_;

  WEB_UI_CONTROLLER_TYPE_DECL();
};

class RewardsPageTopUIConfig
    : public DefaultTopChromeWebUIConfig<RewardsPageTopUI> {
 public:
  RewardsPageTopUIConfig();

  // WebUIConfig::
  bool IsWebUIEnabled(content::BrowserContext* browser_context) override;

  // TopChromeWebUIConfig::
  bool ShouldAutoResizeHost() override;
};

}  // namespace crux_rewards

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_PAGE_TOP_UI_H_
