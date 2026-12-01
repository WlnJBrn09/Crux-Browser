/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/sync/crux_sync_alerts_service_factory.h"

#include <memory>

#include "base/no_destructor.h"
#include "crux/browser/sync/crux_sync_alerts_service.h"
#include "chrome/browser/profiles/incognito_helpers.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/sync/sync_service_factory.h"
#include "components/keyed_service/content/browser_context_dependency_manager.h"
#include "components/pref_registry/pref_registry_syncable.h"

// static
CruxSyncAlertsService* CruxSyncAlertsServiceFactory::GetForBrowserContext(
    content::BrowserContext* context) {
  return static_cast<CruxSyncAlertsService*>(
      GetInstance()->GetServiceForBrowserContext(context, true));
}

// static
CruxSyncAlertsServiceFactory* CruxSyncAlertsServiceFactory::GetInstance() {
  static base::NoDestructor<CruxSyncAlertsServiceFactory> instance;
  return instance.get();
}

CruxSyncAlertsServiceFactory::CruxSyncAlertsServiceFactory()
    : BrowserContextKeyedServiceFactory(
          "CruxSyncAlertsService",
          BrowserContextDependencyManager::GetInstance()) {
  DependsOn(SyncServiceFactory::GetInstance());
}

CruxSyncAlertsServiceFactory::~CruxSyncAlertsServiceFactory() {}

std::unique_ptr<KeyedService>
CruxSyncAlertsServiceFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
  return std::make_unique<CruxSyncAlertsService>(
      Profile::FromBrowserContext(context));
}

content::BrowserContext* CruxSyncAlertsServiceFactory::GetBrowserContextToUse(
    content::BrowserContext* context) const {
  return GetBrowserContextRedirectedInIncognito(context);
}

bool CruxSyncAlertsServiceFactory::ServiceIsCreatedWithBrowserContext() const {
  return true;
}

bool CruxSyncAlertsServiceFactory::ServiceIsNULLWhileTesting() const {
  return true;
}
