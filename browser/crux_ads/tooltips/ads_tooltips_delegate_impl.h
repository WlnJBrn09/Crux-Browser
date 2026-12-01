/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_ADS_TOOLTIPS_ADS_TOOLTIPS_DELEGATE_IMPL_H_
#define CRUX_BROWSER_CRUX_ADS_TOOLTIPS_ADS_TOOLTIPS_DELEGATE_IMPL_H_

#include <string>

#include "crux/browser/crux_ads/tooltips/ads_tooltips_controller.h"
#include "crux/components/crux_ads/browser/tooltips/ads_tooltips_delegate.h"

namespace crux_ads {

class AdsTooltipsDelegateImpl final : public AdsTooltipsDelegate {
 public:
  AdsTooltipsDelegateImpl();

  AdsTooltipsDelegateImpl(const AdsTooltipsDelegateImpl&) = delete;
  AdsTooltipsDelegateImpl& operator=(const AdsTooltipsDelegateImpl&) = delete;

  ~AdsTooltipsDelegateImpl() override = default;

  // AdsTooltipsDelegate:
  void ShowCaptchaTooltip(
      const std::string& payment_id,
      const std::string& captcha_id,
      bool include_cancel_button,
      ShowScheduledCaptchaCallback show_captcha_callback,
      SnoozeScheduledCaptchaCallback snooze_captcha_callback) override;
  void CloseCaptchaTooltip() override;

 private:
  AdsTooltipsController ads_tooltips_controller_;
};

}  // namespace crux_ads

#endif  // CRUX_BROWSER_CRUX_ADS_TOOLTIPS_ADS_TOOLTIPS_DELEGATE_IMPL_H_
