/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/services/crux_wallet/public/cpp/crux_wallet_utils_service.h"

#include <utility>

#include "base/no_destructor.h"
#include "crux/components/services/crux_wallet/public/cpp/crux_wallet_utils_service_in_process_launcher.h"
#include "build/build_config.h"

#if !BUILDFLAG(IS_IOS)
#include "crux/components/services/crux_wallet/content/crux_wallet_utils_service_launcher.h"
#endif

namespace {

bool g_in_process_service_for_testing = false;

}

namespace crux_wallet {

CruxWalletUtilsService::CruxWalletUtilsService() = default;
CruxWalletUtilsService::~CruxWalletUtilsService() = default;

// static
CruxWalletUtilsService* CruxWalletUtilsService::GetInstance() {
  static base::NoDestructor<CruxWalletUtilsService> service;
  return service.get();
}

// static
base::AutoReset<bool>
CruxWalletUtilsService::ScopedInProcessServiceForTesting() {
  return {&g_in_process_service_for_testing, true};
}

void CruxWalletUtilsService::CreateZCashDecoder(
    mojo::PendingReceiver<zcash::mojom::ZCashDecoder> receiver) {
  MaybeLaunchService();
  crux_wallet_utils_service_->CreateZCashDecoderService(std::move(receiver));
}

void CruxWalletUtilsService::MaybeLaunchService() {
  // Don't launch new instance if we already have one running.
  if (crux_wallet_utils_service_.is_bound()) {
    return;
  }

  if (g_in_process_service_for_testing) {
    LaunchInProcessCruxWalletUtilsService(
        crux_wallet_utils_service_.BindNewPipeAndPassReceiver());
    crux_wallet_utils_service_.reset_on_disconnect();
    return;
  }

#if BUILDFLAG(IS_IOS)
  LaunchInProcessCruxWalletUtilsService(
      crux_wallet_utils_service_.BindNewPipeAndPassReceiver());
  crux_wallet_utils_service_.reset_on_disconnect();
#else
  LaunchCruxWalletUtilsService(
      crux_wallet_utils_service_.BindNewPipeAndPassReceiver());
  crux_wallet_utils_service_.reset_on_disconnect();
  // 10 minutes is a default wallet lock time
  crux_wallet_utils_service_.reset_on_idle_timeout(base::Minutes(10));
#endif
}

}  // namespace crux_wallet
