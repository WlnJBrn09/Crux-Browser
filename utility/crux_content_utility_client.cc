/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/utility/crux_content_utility_client.h"

#include <memory>
#include <utility>

#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "mojo/public/cpp/bindings/service_factory.h"

#if !BUILDFLAG(IS_ANDROID)
#include "crux/utility/importer/crux_profile_import_impl.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/components/services/tor/public/interfaces/tor.mojom.h"
#include "crux/components/services/tor/tor_launcher_impl.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/components/services/bat_rewards/public/interfaces/rewards_engine_factory.mojom.h"
#include "crux/components/services/bat_rewards/rewards_engine_factory.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/services/crux_wallet/crux_wallet_utils_service_impl.h"
#include "crux/components/services/crux_wallet/public/mojom/crux_wallet_utils_service.mojom.h"
#endif

namespace {

#if !BUILDFLAG(IS_ANDROID)
auto RunCruxProfileImporter(
    mojo::PendingReceiver<crux::mojom::ProfileImport> receiver) {
  return std::make_unique<CruxProfileImportImpl>(std::move(receiver));
}
#endif

#if BUILDFLAG(ENABLE_TOR)
auto RunTorLauncher(mojo::PendingReceiver<tor::mojom::TorLauncher> receiver) {
  return std::make_unique<tor::TorLauncherImpl>(std::move(receiver));
}
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
auto RunRewardsEngineFactory(
    mojo::PendingReceiver<crux_rewards::mojom::RewardsEngineFactory>
        receiver) {
  return std::make_unique<crux_rewards::internal::RewardsEngineFactory>(
      std::move(receiver));
}
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
auto RunCruxWalletUtilsService(
    mojo::PendingReceiver<crux_wallet::mojom::CruxWalletUtilsService>
        receiver) {
  return std::make_unique<crux_wallet::CruxWalletUtilsServiceImpl>(
      std::move(receiver));
}
#endif

}  // namespace

CruxContentUtilityClient::CruxContentUtilityClient() = default;
CruxContentUtilityClient::~CruxContentUtilityClient() = default;

void CruxContentUtilityClient::RegisterMainThreadServices(
    mojo::ServiceFactory& services) {
#if !BUILDFLAG(IS_ANDROID)
  services.Add(RunCruxProfileImporter);
#endif

#if BUILDFLAG(ENABLE_TOR)
  services.Add(RunTorLauncher);
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  services.Add(RunRewardsEngineFactory);
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  services.Add(RunCruxWalletUtilsService);
#endif

  return ChromeContentUtilityClient::RegisterMainThreadServices(services);
}
