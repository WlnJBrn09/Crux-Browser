// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ntp_background/crux_ntp_custom_background_service_factory.h"

#include <memory>

#include "base/no_destructor.h"
#include "crux/browser/ntp_background/crux_ntp_custom_background_service_delegate.h"
#include "crux/components/ntp_background_images/browser/crux_ntp_custom_background_service.h"
#include "chrome/browser/profiles/profile.h"
#include "components/keyed_service/content/browser_context_dependency_manager.h"

// static
ntp_background_images::CruxNTPCustomBackgroundService*
CruxNTPCustomBackgroundServiceFactory::GetForContext(
    content::BrowserContext* context) {
  return static_cast<ntp_background_images::CruxNTPCustomBackgroundService*>(
      GetInstance()->GetServiceForBrowserContext(context, true));
}

// static
CruxNTPCustomBackgroundServiceFactory*
CruxNTPCustomBackgroundServiceFactory::GetInstance() {
  static base::NoDestructor<CruxNTPCustomBackgroundServiceFactory> instance;
  return instance.get();
}

CruxNTPCustomBackgroundServiceFactory::CruxNTPCustomBackgroundServiceFactory()
    : BrowserContextKeyedServiceFactory(
          "CruxNTPCustomBackgroundService",
          BrowserContextDependencyManager::GetInstance()) {}

CruxNTPCustomBackgroundServiceFactory::
    ~CruxNTPCustomBackgroundServiceFactory() = default;

std::unique_ptr<KeyedService>
CruxNTPCustomBackgroundServiceFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
  // Custom NTP background is only used in normal profile.
  if (!Profile::FromBrowserContext(context)->IsRegularProfile()) {
    return nullptr;
  }

  return std::make_unique<
      ntp_background_images::CruxNTPCustomBackgroundService>(
      std::make_unique<CruxNTPCustomBackgroundServiceDelegate>(
          Profile::FromBrowserContext(context)));
}
