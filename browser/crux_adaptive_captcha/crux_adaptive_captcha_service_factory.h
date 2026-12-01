/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_ADAPTIVE_CAPTCHA_CRUX_ADAPTIVE_CAPTCHA_SERVICE_FACTORY_H_
#define CRUX_BROWSER_CRUX_ADAPTIVE_CAPTCHA_CRUX_ADAPTIVE_CAPTCHA_SERVICE_FACTORY_H_

#include <memory>

#include "components/keyed_service/content/browser_context_keyed_service_factory.h"
#include "content/public/browser/browser_context.h"

class Profile;

namespace base {
template <typename T>
class NoDestructor;
}  // namespace base

namespace crux_adaptive_captcha {

class CruxAdaptiveCaptchaService;

class CruxAdaptiveCaptchaServiceFactory
    : public BrowserContextKeyedServiceFactory {
 public:
  static CruxAdaptiveCaptchaService* GetForProfile(Profile* profile);
  static CruxAdaptiveCaptchaServiceFactory* GetInstance();

 private:
  friend base::NoDestructor<CruxAdaptiveCaptchaServiceFactory>;

  CruxAdaptiveCaptchaServiceFactory();
  ~CruxAdaptiveCaptchaServiceFactory() override;

  CruxAdaptiveCaptchaServiceFactory(
      const CruxAdaptiveCaptchaServiceFactory&) = delete;
  CruxAdaptiveCaptchaServiceFactory& operator=(
      const CruxAdaptiveCaptchaServiceFactory&) = delete;

  // BrowserContextKeyedServiceFactory overrides:
  std::unique_ptr<KeyedService> BuildServiceInstanceForBrowserContext(
      content::BrowserContext* context) const override;
};

}  // namespace crux_adaptive_captcha

#endif  // CRUX_BROWSER_CRUX_ADAPTIVE_CAPTCHA_CRUX_ADAPTIVE_CAPTCHA_SERVICE_FACTORY_H_
