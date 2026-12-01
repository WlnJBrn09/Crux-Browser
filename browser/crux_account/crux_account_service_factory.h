/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_ACCOUNT_CRUX_ACCOUNT_SERVICE_FACTORY_H_
#define CRUX_BROWSER_CRUX_ACCOUNT_CRUX_ACCOUNT_SERVICE_FACTORY_H_

#include <memory>

#include "base/no_destructor.h"
#include "chrome/browser/profiles/profile_keyed_service_factory.h"

class KeyedService;

namespace content {
class BrowserContext;
}

namespace crux_account {

class CruxAccountService;

class CruxAccountServiceFactory : public ProfileKeyedServiceFactory {
 public:
  CruxAccountServiceFactory(const CruxAccountServiceFactory&) = delete;
  CruxAccountServiceFactory& operator=(const CruxAccountServiceFactory&) =
      delete;

  static CruxAccountServiceFactory* GetInstance();
  static CruxAccountService* GetFor(content::BrowserContext* context);

 private:
  friend base::NoDestructor<CruxAccountServiceFactory>;

  CruxAccountServiceFactory();
  ~CruxAccountServiceFactory() override;

  // BrowserContextKeyedServiceFactory:
  bool ServiceIsCreatedWithBrowserContext() const override;

  bool ServiceIsNULLWhileTesting() const override;

  std::unique_ptr<KeyedService> BuildServiceInstanceForBrowserContext(
      content::BrowserContext* context) const override;
};

}  // namespace crux_account

#endif  // CRUX_BROWSER_CRUX_ACCOUNT_CRUX_ACCOUNT_SERVICE_FACTORY_H_
