/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_SYNC_CRUX_SYNC_ALERTS_SERVICE_FACTORY_H_
#define CRUX_BROWSER_SYNC_CRUX_SYNC_ALERTS_SERVICE_FACTORY_H_

#include <memory>

#include "components/keyed_service/content/browser_context_keyed_service_factory.h"

namespace base {
template <typename T>
class NoDestructor;
}  // namespace base

class CruxSyncAlertsService;

class CruxSyncAlertsServiceFactory : public BrowserContextKeyedServiceFactory {
 public:
  CruxSyncAlertsServiceFactory(const CruxSyncAlertsServiceFactory&) = delete;
  CruxSyncAlertsServiceFactory& operator=(
      const CruxSyncAlertsServiceFactory&) = delete;

  static CruxSyncAlertsService* GetForBrowserContext(
      content::BrowserContext* context);

  static CruxSyncAlertsServiceFactory* GetInstance();

 private:
  friend base::NoDestructor<CruxSyncAlertsServiceFactory>;

  CruxSyncAlertsServiceFactory();
  ~CruxSyncAlertsServiceFactory() override;

  // BrowserContextKeyedServiceFactory:
  std::unique_ptr<KeyedService> BuildServiceInstanceForBrowserContext(
      content::BrowserContext* context) const override;
  content::BrowserContext* GetBrowserContextToUse(
      content::BrowserContext* context) const override;
  bool ServiceIsCreatedWithBrowserContext() const override;
  bool ServiceIsNULLWhileTesting() const override;
};

#endif  // CRUX_BROWSER_SYNC_CRUX_SYNC_ALERTS_SERVICE_FACTORY_H_
