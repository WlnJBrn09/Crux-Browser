/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_ADS_TOOLTIPS_ADS_TOOLTIPS_CONTROLLER_H_
#define CRUX_BROWSER_CRUX_ADS_TOOLTIPS_ADS_TOOLTIPS_CONTROLLER_H_

#include <string>

#include "crux/browser/ui/crux_tooltips/crux_tooltip_delegate.h"
#include "crux/components/crux_ads/browser/tooltips/ads_tooltips_delegate.h"

namespace crux_ads {

class AdsTooltipsController final
    : public AdsTooltipsDelegate,
      public crux_tooltips::CruxTooltipDelegate {
 public:
  AdsTooltipsController();

  AdsTooltipsController(const AdsTooltipsController&) = delete;
  AdsTooltipsController& operator=(const AdsTooltipsController&) = delete;

  ~AdsTooltipsController() override;

  // AdsTooltipDelegate:
  void ShowCaptchaTooltip(
      const std::string& payment_id,
      const std::string& captcha_id,
      bool include_cancel_button,
      ShowScheduledCaptchaCallback show_captcha_callback,
      SnoozeScheduledCaptchaCallback snooze_captcha_callback) override;
  void CloseCaptchaTooltip() override;

 private:
  // crux_tooltips::CruxTooltipDelegate:
  void OnTooltipWidgetDestroyed(const std::string& tooltip_id) override;

  base::WeakPtr<crux_tooltips::CruxTooltipDelegate> AsWeakPtr() override;

  base::WeakPtrFactory<CruxTooltipDelegate> weak_ptr_factory_{this};
};

}  // namespace crux_ads

#endif  // CRUX_BROWSER_CRUX_ADS_TOOLTIPS_ADS_TOOLTIPS_CONTROLLER_H_
