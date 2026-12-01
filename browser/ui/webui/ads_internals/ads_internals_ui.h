// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_ADS_INTERNALS_ADS_INTERNALS_UI_H_
#define CRUX_BROWSER_UI_WEBUI_ADS_INTERNALS_ADS_INTERNALS_UI_H_

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_ads/core/browser/internals/ads_internals_handler.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/components/services/bat_ads/public/interfaces/bat_ads.mojom.h"
#include "content/public/browser/web_ui_controller.h"
#include "content/public/browser/webui_config.h"
#include "content/public/common/url_constants.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/ui/webui/ads_internals/ads_internals_logs_handler.h"
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

namespace crux_rewards {
class RewardsService;
}  // namespace crux_rewards

class AdsInternalsUI;

class AdsInternalsUIConfig
    : public content::DefaultWebUIConfig<AdsInternalsUI> {
 public:
  AdsInternalsUIConfig()
      : DefaultWebUIConfig(content::kChromeUIScheme, kAdsInternalsHost) {}

  bool IsWebUIEnabled(content::BrowserContext* browser_context) override;
};

class AdsInternalsUI : public content::WebUIController {
 public:
  explicit AdsInternalsUI(content::WebUI* web_ui);

  AdsInternalsUI(const AdsInternalsUI&) = delete;
  AdsInternalsUI& operator=(const AdsInternalsUI&) = delete;

  ~AdsInternalsUI() override;

  void BindInterface(
      mojo::PendingReceiver<bat_ads::mojom::AdsInternals> pending_receiver);
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  void BindInterface(
      mojo::PendingReceiver<bat_ads::mojom::AdsInternalsLogs> pending_receiver);
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

 private:
  AdsInternalsHandler handler_;
  const raw_ptr<crux_rewards::RewardsService> rewards_service_;  // Not owned.
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  AdsInternalsLogsHandler logs_handler_;
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

  WEB_UI_CONTROLLER_TYPE_DECL();
};

#endif  // CRUX_BROWSER_UI_WEBUI_ADS_INTERNALS_ADS_INTERNALS_UI_H_
