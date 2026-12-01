/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_CONTEXT_UTILS_H_
#define CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_CONTEXT_UTILS_H_

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_WALLET));

namespace content {
class BrowserContext;
}

namespace crux_wallet {

bool IsAllowedForContext(content::BrowserContext* context);

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_CONTEXT_UTILS_H_
