/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"

#include <utility>

#include "base/feature_list.h"
#include "base/no_destructor.h"
#include "base/notreached.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/browser/crux_vpn/vpn_utils.h"
#include "crux/browser/misc_metrics/process_misc_metrics.h"
#include "crux/browser/misc_metrics/uptime_monitor_impl.h"
#include "crux/browser/skus/skus_service_factory.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/features.h"
#include "crux/components/skus/common/features.h"
#include "build/build_config.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/incognito_helpers.h"
#include "chrome/browser/profiles/profile.h"
#include "components/keyed_service/content/browser_context_dependency_manager.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/storage_partition.h"

#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
#include "crux/components/crux_vpn/browser/crux_vpn_service_impl.h"
#if BUILDFLAG(IS_WIN)
#include "crux/browser/crux_vpn/dns/crux_vpn_dns_observer_factory_win.h"
#include "crux/browser/crux_vpn/dns/crux_vpn_dns_observer_service_win.h"
#include "crux/browser/crux_vpn/win/crux_vpn_service_delegate_win.h"
#include "crux/browser/crux_vpn/win/crux_vpn_wireguard_observer_factory_win.h"
#include "crux/browser/crux_vpn/win/crux_vpn_wireguard_observer_service_win.h"
#endif  // IS_WIN
#endif  // ENABLE_CRUX_VPN_V1

#if BUILDFLAG(ENABLE_CRUX_VPN_V2)
#include "crux/components/crux_vpn/browser/v2/crux_vpn_service_impl.h"
#endif  // BUILDFLAG(ENABLE_CRUX_VPN_V2)

namespace crux_vpn {
namespace {

#if BUILDFLAG(ENABLE_CRUX_VPN_V2)

std::unique_ptr<KeyedService> BuildVpnService_V2(
    content::BrowserContext* context) {
  auto* local_state = g_browser_process->local_state();
  auto* profile_prefs = user_prefs::UserPrefs::Get(context);
  crux_vpn::MigrateVPNSettings(profile_prefs, local_state);

  return std::make_unique<v2::CruxVpnServiceImpl>(
      local_state, profile_prefs,
      context->GetDefaultStoragePartition()
          ->GetURLLoaderFactoryForBrowserProcess(),
      base::BindRepeating(
          [](content::BrowserContext* context) {
            return skus::SkusServiceFactory::GetForContext(context);
          },
          context));
}

#endif  // BUILDFLAG(ENABLE_CRUX_VPN_V2)

#if BUILDFLAG(ENABLE_CRUX_VPN_V1)

std::unique_ptr<KeyedService> BuildVpnService_V1(
    content::BrowserContext* context) {
#if !BUILDFLAG(IS_ANDROID)
  if (!g_crux_browser_process->crux_vpn_connection_manager()) {
    return nullptr;
  }
#endif

  auto* default_storage_partition = context->GetDefaultStoragePartition();
  auto shared_url_loader_factory =
      default_storage_partition->GetURLLoaderFactoryForBrowserProcess();
  auto* local_state = g_browser_process->local_state();
  crux_vpn::MigrateVPNSettings(user_prefs::UserPrefs::Get(context),
                                local_state);
  auto callback = base::BindRepeating(
      [](content::BrowserContext* context) {
        return skus::SkusServiceFactory::GetForContext(context);
      },
      context);

  // Get the UptimeMonitor from ProcessMiscMetrics
  base::WeakPtr<misc_metrics::UptimeMonitor> uptime_monitor = nullptr;
  if (g_crux_browser_process &&
      g_crux_browser_process->process_misc_metrics() &&
      g_crux_browser_process->process_misc_metrics()->uptime_monitor()) {
    uptime_monitor = g_crux_browser_process->process_misc_metrics()
                         ->uptime_monitor()
                         ->GetWeakPtr();
  }

  auto vpn_service = std::make_unique<CruxVpnServiceImpl>(
      g_crux_browser_process->crux_vpn_connection_manager(),
      shared_url_loader_factory, local_state,
      user_prefs::UserPrefs::Get(context), uptime_monitor, callback);
#if BUILDFLAG(IS_WIN)
  vpn_service->set_delegate(std::make_unique<CruxVPNServiceDelegateWin>());
  if (auto* wg_observer_service =
          crux_vpn::CruxVpnWireguardObserverFactory::GetInstance()
              ->GetServiceForContext(context)) {
    wg_observer_service->Observe(vpn_service.get());
  }
  if (auto* dns_observer_service =
          crux_vpn::CruxVpnDnsObserverFactory::GetInstance()
              ->GetServiceForContext(context)) {
    dns_observer_service->Observe(vpn_service.get());
  }
#endif

  return vpn_service;
}

#endif  // BUILDFLAG(ENABLE_CRUX_VPN_V1)

std::unique_ptr<KeyedService> BuildVpnService(
    content::BrowserContext* context) {
  if (!crux_vpn::IsAllowedForContext(context)) {
    return nullptr;
  }

#if BUILDFLAG(ENABLE_CRUX_VPN_V2)
  if (base::FeatureList::IsEnabled(features::kCruxVPNExperimentalV2)) {
    return BuildVpnService_V2(context);
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
  return BuildVpnService_V1(context);
#else
  NOTREACHED() << "No VPN implementation available";
#endif
}

}  // namespace

// static
CruxVpnServiceFactory* CruxVpnServiceFactory::GetInstance() {
  static base::NoDestructor<CruxVpnServiceFactory> instance;
  return instance.get();
}

#if BUILDFLAG(IS_ANDROID)
// static
mojo::PendingRemote<crux_vpn::mojom::ServiceHandler>
CruxVpnServiceFactory::GetRemoteForProfile(Profile* profile) {
  auto* service = static_cast<CruxVpnService*>(
      GetInstance()->GetServiceForBrowserContext(profile, true));

  if (!service) {
    return mojo::PendingRemote<crux_vpn::mojom::ServiceHandler>();
  }

  return service->MakeRemote();
}
#endif  // BUILDFLAG(IS_ANDROID)

// static
CruxVpnService* CruxVpnServiceFactory::GetForProfile(Profile* profile) {
  return static_cast<CruxVpnService*>(
      GetInstance()->GetServiceForBrowserContext(profile, true));
}

// static
void CruxVpnServiceFactory::BindForContext(
    content::BrowserContext* context,
    mojo::PendingReceiver<crux_vpn::mojom::ServiceHandler> receiver) {
  auto* service = static_cast<CruxVpnService*>(
      GetInstance()->GetServiceForBrowserContext(context, true));
  if (service) {
    service->BindInterface(std::move(receiver));
  }
}

CruxVpnServiceFactory::CruxVpnServiceFactory()
    : BrowserContextKeyedServiceFactory(
          "CruxVpnService",
          BrowserContextDependencyManager::GetInstance()) {
  DependsOn(skus::SkusServiceFactory::GetInstance());
#if BUILDFLAG(ENABLE_CRUX_VPN_V1) && BUILDFLAG(IS_WIN)
  DependsOn(crux_vpn::CruxVpnWireguardObserverFactory::GetInstance());
  DependsOn(crux_vpn::CruxVpnDnsObserverFactory::GetInstance());
#endif  // BUILDFLAG(ENABLE_CRUX_VPN_V1) && BUILDFLAG(IS_WIN)
}

CruxVpnServiceFactory::~CruxVpnServiceFactory() = default;

std::unique_ptr<KeyedService>
CruxVpnServiceFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
  return BuildVpnService(context);
}

// static
BrowserContextKeyedServiceFactory::TestingFactory
CruxVpnServiceFactory::GetDefaultFactory() {
  return base::BindRepeating(&BuildVpnService);
}

void CruxVpnServiceFactory::RegisterProfilePrefs(
    user_prefs::PrefRegistrySyncable* registry) {
  crux_vpn::RegisterProfilePrefs(registry);
}

}  // namespace crux_vpn
