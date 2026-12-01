/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_ADS_TOOLTIPS_ADS_CAPTCHA_TOOLTIP_H_
#define CRUX_BROWSER_CRUX_ADS_TOOLTIPS_ADS_CAPTCHA_TOOLTIP_H_

#include <string>

#include "crux/browser/ui/crux_tooltips/crux_tooltip.h"
#include "crux/browser/ui/crux_tooltips/crux_tooltip_attributes.h"
#include "crux/components/crux_ads/browser/tooltips/ads_tooltips_delegate.h"

namespace crux_ads {

inline constexpr char kScheduledCaptchaTooltipId[] = "scheduled-captcha";

class AdsCaptchaTooltip final : public crux_tooltips::CruxTooltip {
 public:
  AdsCaptchaTooltip(ShowScheduledCaptchaCallback show_captcha_callback,
                    SnoozeScheduledCaptchaCallback snooze_captcha_callback,
                    const crux_tooltips::CruxTooltipAttributes& attributes,
                    const std::string& payment_id,
                    const std::string& captcha_id);

  AdsCaptchaTooltip(const AdsCaptchaTooltip&) = delete;
  AdsCaptchaTooltip& operator=(const AdsCaptchaTooltip&) = delete;

  ~AdsCaptchaTooltip() override;

  const std::string& payment_id() const { return payment_id_; }
  const std::string& captcha_id() const { return captcha_id_; }

  // crux_tooltips::CruxTooltip:
  void PerformOkButtonAction() override;
  void PerformCancelButtonAction() override;

 private:
  ShowScheduledCaptchaCallback show_captcha_callback_;
  SnoozeScheduledCaptchaCallback snooze_captcha_callback_;
  std::string payment_id_;
  std::string captcha_id_;
};

}  // namespace crux_ads

#endif  // CRUX_BROWSER_CRUX_ADS_TOOLTIPS_ADS_CAPTCHA_TOOLTIP_H_
