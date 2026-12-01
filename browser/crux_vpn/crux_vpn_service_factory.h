/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_VPN_CRUX_VPN_SERVICE_FACTORY_H_
#define CRUX_BROWSER_CRUX_VPN_CRUX_VPN_SERVICE_FACTORY_H_

#include <memory>

#include "crux/components/crux_vpn/common/mojom/crux_vpn.mojom.h"
#include "build/build_config.h"
#include "components/keyed_service/content/browser_context_keyed_service_factory.h"
#if BUILDFLAG(IS_ANDROID)
#include "mojo/public/cpp/bindings/pending_remote.h"
#endif  // BUILDFLAG(IS_ANDROID)

class Profile;

namespace base {
template <typename T>
class NoDestructor;
}  // namespace base

namespace crux_vpn {

class CruxVpnService;

class CruxVpnServiceFactory : public BrowserContextKeyedServiceFactory {
 public:
  static CruxVpnService* GetForProfile(Profile* profile);
#if BUILDFLAG(IS_ANDROID)
  static mojo::PendingRemote<crux_vpn::mojom::ServiceHandler>
  GetRemoteForProfile(Profile* profile);
#endif  // BUILDFLAG(IS_ANDROID)
  static CruxVpnServiceFactory* GetInstance();

  CruxVpnServiceFactory(const CruxVpnServiceFactory&) = delete;
  CruxVpnServiceFactory& operator=(const CruxVpnServiceFactory&) = delete;

  static void BindForContext(
      content::BrowserContext* context,
      mojo::PendingReceiver<crux_vpn::mojom::ServiceHandler> receiver);

  // Returns the default factory, useful in tests.
  static TestingFactory GetDefaultFactory();

 private:
  friend base::NoDestructor<CruxVpnServiceFactory>;

  CruxVpnServiceFactory();
  ~CruxVpnServiceFactory() override;

  // BrowserContextKeyedServiceFactory overrides:
  std::unique_ptr<KeyedService> BuildServiceInstanceForBrowserContext(
      content::BrowserContext* context) const override;
  void RegisterProfilePrefs(
      user_prefs::PrefRegistrySyncable* registry) override;
};

}  // namespace crux_vpn

#endif  // CRUX_BROWSER_CRUX_VPN_CRUX_VPN_SERVICE_FACTORY_H_
