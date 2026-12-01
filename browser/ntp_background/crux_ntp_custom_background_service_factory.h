/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_NTP_BACKGROUND_CRUX_NTP_CUSTOM_BACKGROUND_SERVICE_FACTORY_H_
#define CRUX_BROWSER_NTP_BACKGROUND_CRUX_NTP_CUSTOM_BACKGROUND_SERVICE_FACTORY_H_

#include <memory>

#include "components/keyed_service/content/browser_context_keyed_service_factory.h"

namespace base {
template <typename T>
class NoDestructor;
}  // namespace base

namespace ntp_background_images {
class CruxNTPCustomBackgroundService;
}  // namespace ntp_background_images

class CruxNTPCustomBackgroundServiceFactory
    : public BrowserContextKeyedServiceFactory {
 public:
  static ntp_background_images::CruxNTPCustomBackgroundService* GetForContext(
      content::BrowserContext* context);
  static CruxNTPCustomBackgroundServiceFactory* GetInstance();

 private:
  friend base::NoDestructor<CruxNTPCustomBackgroundServiceFactory>;

  CruxNTPCustomBackgroundServiceFactory();
  ~CruxNTPCustomBackgroundServiceFactory() override;

  CruxNTPCustomBackgroundServiceFactory(
      const CruxNTPCustomBackgroundServiceFactory&) = delete;
  CruxNTPCustomBackgroundServiceFactory& operator=(
      const CruxNTPCustomBackgroundServiceFactory&) = delete;

  // BrowserContextKeyedServiceFactory overrides:
  std::unique_ptr<KeyedService> BuildServiceInstanceForBrowserContext(
      content::BrowserContext* context) const override;
};

#endif  // CRUX_BROWSER_NTP_BACKGROUND_CRUX_NTP_CUSTOM_BACKGROUND_SERVICE_FACTORY_H_
