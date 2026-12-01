// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#include "crux/browser/crux_news/crux_news_controller_factory.h"

#include <memory>

#include "base/no_destructor.h"
#include "crux/browser/crux_news/direct_feed_fetcher_delegate_impl.h"
#include "crux/browser/crux_stats/first_run_util.h"
#include "crux/components/crux_news/browser/crux_news_controller.h"
#include "crux/components/crux_policy/policy_initialization_waiter.h"
#include "build/build_config.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/favicon/favicon_service_factory.h"
#include "chrome/browser/history/history_service_factory.h"
#include "chrome/browser/policy/profile_policy_connector.h"
#include "chrome/browser/profiles/incognito_helpers.h"
#include "chrome/browser/profiles/profile.h"
#include "components/keyed_service/content/browser_context_dependency_manager.h"
#include "components/keyed_service/core/service_access_type.h"
#include "components/policy/core/common/policy_service.h"
#include "content/public/browser/browser_context.h"

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/crux_news/crux_news_controller_delegate_impl.h"
#endif

namespace crux_news {

// static
CruxNewsControllerFactory* CruxNewsControllerFactory::GetInstance() {
  static base::NoDestructor<CruxNewsControllerFactory> instance;
  return instance.get();
}

// static
CruxNewsController* CruxNewsControllerFactory::GetForBrowserContext(
    content::BrowserContext* context) {
  return static_cast<CruxNewsController*>(
      GetInstance()->GetServiceForBrowserContext(context, true));
}

// static
mojo::PendingRemote<mojom::CruxNewsController>
CruxNewsControllerFactory::GetRemoteForProfile(Profile* profile) {
  auto* service = static_cast<CruxNewsController*>(
      GetInstance()->GetServiceForBrowserContext(profile, true));
  if (!service) {
    return mojo::PendingRemote<mojom::CruxNewsController>();
  }

  return service->MakeRemote();
}

CruxNewsControllerFactory::CruxNewsControllerFactory()
    : BrowserContextKeyedServiceFactory(
          "CruxNewsControllerFactory",
          BrowserContextDependencyManager::GetInstance()) {
  DependsOn(HistoryServiceFactory::GetInstance());
  DependsOn(HostContentSettingsMapFactory::GetInstance());
}

CruxNewsControllerFactory::~CruxNewsControllerFactory() = default;

bool CruxNewsControllerFactory::ServiceIsCreatedWithBrowserContext() const {
  return true;
}

std::unique_ptr<KeyedService>
CruxNewsControllerFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
  if (!Profile::FromBrowserContext(context)->IsRegularProfile()) {
    return nullptr;
  }
  auto* profile = Profile::FromBrowserContext(context);
  if (!profile) {
    return nullptr;
  }
  auto* history_service = HistoryServiceFactory::GetForProfile(
      profile, ServiceAccessType::EXPLICIT_ACCESS);
  auto* host_content_settings_map =
      HostContentSettingsMapFactory::GetForProfile(profile);

  policy::PolicyService* policy_service = nullptr;
  if (auto* policy_connector = profile->GetProfilePolicyConnector()) {
    policy_service = policy_connector->policy_service();
  }
  auto policy_initialization_waiter =
      std::make_unique<crux_policy::PolicyInitializationWaiter>(
          policy_service);

  // The settings delegate opens the New Tab Page, which only exists on desktop;
  // a null delegate is fine, CruxNewsController::OpenSettings() no-ops then.
  std::unique_ptr<CruxNewsController::Delegate> delegate;
#if !BUILDFLAG(IS_ANDROID)
  delegate = std::make_unique<CruxNewsControllerDelegateImpl>(profile);
#endif

  return std::make_unique<CruxNewsController>(
      profile->GetPrefs(), std::move(policy_initialization_waiter),
      history_service, profile->GetURLLoaderFactory(),
      std::make_unique<DirectFeedFetcherDelegateImpl>(
          host_content_settings_map),
      std::move(delegate),
      crux_stats::IsFirstRun(g_browser_process->local_state()),
      crux_stats::GetFirstRunTime(g_browser_process->local_state()));
}

bool CruxNewsControllerFactory::ServiceIsNULLWhileTesting() const {
  // CruxNewsController expects non-null FaviconService, HistoryService, and
  // SharedURLLoaderFactory. All of these are nullptr in unit tests.
  return true;
}

}  // namespace crux_news
