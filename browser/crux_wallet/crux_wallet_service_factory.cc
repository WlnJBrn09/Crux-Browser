/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"

#include <memory>
#include <utility>

#include "base/no_destructor.h"
#include "crux/browser/crux_wallet/crux_wallet_context_utils.h"
#include "crux/components/crux_wallet/browser/bitcoin/bitcoin_wallet_service.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service_delegate.h"
#include "crux/components/crux_wallet/browser/json_rpc_service.h"
#include "crux/components/crux_wallet/browser/tx_service.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/profiles/incognito_helpers.h"
#include "chrome/browser/profiles/profile.h"
#include "components/keyed_service/content/browser_context_dependency_manager.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/storage_partition.h"

namespace crux_wallet {

// static
CruxWalletServiceFactory* CruxWalletServiceFactory::GetInstance() {
  static base::NoDestructor<CruxWalletServiceFactory> instance;
  return instance.get();
}

// static
CruxWalletService* CruxWalletServiceFactory::GetServiceForContext(
    content::BrowserContext* context) {
  if (!IsAllowedForContext(context)) {
    return nullptr;
  }
  return static_cast<CruxWalletService*>(
      GetInstance()->GetServiceForBrowserContext(context, true));
}

CruxWalletServiceFactory::CruxWalletServiceFactory()
    : BrowserContextKeyedServiceFactory(
          "CruxWalletService",
          BrowserContextDependencyManager::GetInstance()) {
  DependsOn(HostContentSettingsMapFactory::GetInstance());
}

CruxWalletServiceFactory::~CruxWalletServiceFactory() = default;

std::unique_ptr<KeyedService>
CruxWalletServiceFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
  return std::make_unique<CruxWalletService>(
      context->GetDefaultStoragePartition()
          ->GetURLLoaderFactoryForBrowserProcess(),
      CruxWalletServiceDelegate::Create(context),
      user_prefs::UserPrefs::Get(context), g_browser_process->local_state(),
      HostContentSettingsMapFactory::GetForProfile(context));
}

content::BrowserContext* CruxWalletServiceFactory::GetBrowserContextToUse(
    content::BrowserContext* context) const {
  return context;
}

bool CruxWalletServiceFactory::ServiceIsNULLWhileTesting() const {
  // Using BrowserTabStripTracker in CruxWalletServiceDelegate can cause
  // upstream tests to crash if they don't have the correct order of
  // creation/destruction of profiles and calls to
  // SetUpGlobalFeaturesForTesting/TearDownGlobalFeaturesForTesting because
  // BrowserTabStripTracker relies on global features. By default, make this
  // service NULL for testing and create it manually in tests when needed.
  return true;
}

}  // namespace crux_wallet
