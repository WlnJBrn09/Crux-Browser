/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADAPTIVE_CAPTCHA_CRUX_ADAPTIVE_CAPTCHA_DELEGATE_H_
#define CRUX_COMPONENTS_CRUX_ADAPTIVE_CAPTCHA_CRUX_ADAPTIVE_CAPTCHA_DELEGATE_H_

#include <string>

namespace crux_adaptive_captcha {

class CruxAdaptiveCaptchaDelegate {
 public:
  virtual ~CruxAdaptiveCaptchaDelegate() = default;

  virtual bool ShowScheduledCaptcha(const std::string& payment_id,
                                    const std::string& captcha_id) = 0;
};

}  // namespace crux_adaptive_captcha

#endif  // CRUX_COMPONENTS_CRUX_ADAPTIVE_CAPTCHA_CRUX_ADAPTIVE_CAPTCHA_DELEGATE_H_
