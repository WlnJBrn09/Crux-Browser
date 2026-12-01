/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/profiles/crux_renderer_updater_factory.h"

#include "base/no_destructor.h"
#include "crux/browser/profiles/crux_renderer_updater.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#endif

CruxRendererUpdaterFactory::CruxRendererUpdaterFactory()
    : ProfileKeyedServiceFactory(
          "CruxRendererUpdater",
          ProfileSelections::Builder()
              .WithRegular(ProfileSelection::kOwnInstance)
              .WithGuest(ProfileSelection::kOwnInstance)
              .Build()) {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  DependsOn(crux_wallet::CruxWalletServiceFactory::GetInstance());
#endif
}

CruxRendererUpdaterFactory::~CruxRendererUpdaterFactory() = default;

// static
CruxRendererUpdaterFactory* CruxRendererUpdaterFactory::GetInstance() {
  static base::NoDestructor<CruxRendererUpdaterFactory> instance;
  return instance.get();
}

// static
CruxRendererUpdater* CruxRendererUpdaterFactory::GetForProfile(
    Profile* profile) {
  return static_cast<CruxRendererUpdater*>(
      GetInstance()->GetServiceForBrowserContext(profile, true));
}

std::unique_ptr<KeyedService>
CruxRendererUpdaterFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  auto* crux_wallet_service =
      crux_wallet::CruxWalletServiceFactory::GetServiceForContext(context);

  auto* keyring_service =
      crux_wallet_service ? crux_wallet_service->keyring_service() : nullptr;
  return std::make_unique<CruxRendererUpdater>(
      static_cast<Profile*>(context), keyring_service,
      g_browser_process->local_state());
#else
  return std::make_unique<CruxRendererUpdater>(
      static_cast<Profile*>(context), g_browser_process->local_state());
#endif
}

bool CruxRendererUpdaterFactory::ServiceIsCreatedWithBrowserContext() const {
  return true;
}
