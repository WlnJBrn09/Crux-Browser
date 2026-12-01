/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_SERVICE_FACTORY_H_
#define CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_SERVICE_FACTORY_H_

#include <memory>

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "components/keyed_service/content/browser_context_keyed_service_factory.h"
#include "components/keyed_service/core/keyed_service.h"
#include "content/public/browser/browser_context.h"

static_assert(BUILDFLAG(ENABLE_CRUX_WALLET));
namespace base {
template <typename T>
class NoDestructor;
}  // namespace base

namespace crux_wallet {

class CruxWalletService;
class JsonRpcService;

class CruxWalletServiceFactory : public BrowserContextKeyedServiceFactory {
 public:
  static CruxWalletService* GetServiceForContext(
      content::BrowserContext* context);
  static CruxWalletServiceFactory* GetInstance();

 private:
  friend base::NoDestructor<CruxWalletServiceFactory>;

  CruxWalletServiceFactory();
  ~CruxWalletServiceFactory() override;

  CruxWalletServiceFactory(const CruxWalletServiceFactory&) = delete;
  CruxWalletServiceFactory& operator=(const CruxWalletServiceFactory&) =
      delete;

  std::unique_ptr<KeyedService> BuildServiceInstanceForBrowserContext(
      content::BrowserContext* context) const override;
  content::BrowserContext* GetBrowserContextToUse(
      content::BrowserContext* context) const override;
  bool ServiceIsNULLWhileTesting() const override;
};

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_SERVICE_FACTORY_H_
