/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <memory>

#include "crux/components/crux_wallet/browser/crux_wallet_service_delegate.h"
#include "build/build_config.h"
#include "content/public/browser/browser_context.h"

#if BUILDFLAG(IS_ANDROID)
#include "crux/browser/crux_wallet/crux_wallet_service_delegate_impl_android.h"
#else
#include "crux/browser/crux_wallet/crux_wallet_service_delegate_impl.h"
#endif

namespace crux_wallet {

// static
std::unique_ptr<CruxWalletServiceDelegate> CruxWalletServiceDelegate::Create(
    content::BrowserContext* browser_context) {
  return std::make_unique<CruxWalletServiceDelegateImpl>(browser_context);
}

}  // namespace crux_wallet
