/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_account/crux_account_service_factory.h"

#include "crux/components/crux_account/crux_account_service.h"
#include "crux/components/crux_account/features.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/storage_partition.h"

namespace crux_account {

// static
CruxAccountServiceFactory* CruxAccountServiceFactory::GetInstance() {
  static base::NoDestructor<CruxAccountServiceFactory> instance;
  return instance.get();
}

// static
CruxAccountService* CruxAccountServiceFactory::GetFor(
    content::BrowserContext* context) {
  CHECK(context);
  return static_cast<CruxAccountService*>(
      GetInstance()->GetServiceForContext(context, true));
}

CruxAccountServiceFactory::CruxAccountServiceFactory()
    : ProfileKeyedServiceFactory("CruxAccountService") {
  CHECK(features::IsCruxAccountEnabled());
}

CruxAccountServiceFactory::~CruxAccountServiceFactory() = default;

bool CruxAccountServiceFactory::ServiceIsCreatedWithBrowserContext() const {
  return true;
}

bool CruxAccountServiceFactory::ServiceIsNULLWhileTesting() const {
  return true;
}

std::unique_ptr<KeyedService>
CruxAccountServiceFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
  CHECK(context);
  return std::make_unique<CruxAccountService>(
      Profile::FromBrowserContext(context)->GetPrefs(),
      context->GetDefaultStoragePartition()
          ->GetURLLoaderFactoryForBrowserProcess(),
      g_browser_process->os_crypt_async());
}

}  // namespace crux_account
