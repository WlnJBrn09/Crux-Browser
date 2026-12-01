/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_PROVIDER_DELEGATE_IMPL_HELPER_TEST_UTIL_H_
#define CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_PROVIDER_DELEGATE_IMPL_HELPER_TEST_UTIL_H_

#include <string_view>

#include "base/auto_reset.h"
#include "base/functional/callback.h"

namespace crux_wallet {

// These are scope managers to set specific callbacks for certain test-only
// events.

class ScopedAccountCreationCallbackForTesting {
 public:
  explicit ScopedAccountCreationCallbackForTesting(
      base::OnceCallback<void(std::string_view)> callback);
  ScopedAccountCreationCallbackForTesting(
      const ScopedAccountCreationCallbackForTesting&) = delete;
  ScopedAccountCreationCallbackForTesting& operator=(
      const ScopedAccountCreationCallbackForTesting&) = delete;
  ~ScopedAccountCreationCallbackForTesting();

 private:
  base::OnceCallback<void(std::string_view)> callback_;
  base::AutoReset<base::OnceCallback<void(std::string_view)>*> resetter_;
};

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_PROVIDER_DELEGATE_IMPL_HELPER_TEST_UTIL_H_
