/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_PROVIDER_DELEGATE_IMPL_HELPER_H_
#define CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_PROVIDER_DELEGATE_IMPL_HELPER_H_

#include <string_view>

#include "base/auto_reset.h"
#include "base/functional/callback.h"
#include "crux/components/crux_wallet/common/mojom/crux_wallet_common.mojom-forward.h"
#include "build/build_config.h"

namespace content {
class WebContents;
}

// UI helper functions which are platform-dependent.
namespace crux_wallet {

// Show wallet panel, which handles permission UI, sign message confirmation,
// ...etc.
void ShowPanel(content::WebContents* web_contents);

// Show native Crux Wallet backup UI - Used only by Android.
void ShowWalletBackup();

// Show native Crux Wallet unlock screen - Used only by Android.
void UnlockWallet();

// Show account creation page for keyring id
void ShowAccountCreation(content::WebContents* web_contents,
                         crux_wallet::mojom::CoinType coin_type);

// Triggers when any kind interaction from a DApp is detected
void WalletInteractionDetected(content::WebContents* web_contents);

// Check are web3 notifications allowed or not. Used on Android to
// show or not a permissions prompt dialog
bool IsWeb3NotificationAllowed();

// These are test only functions for certain events, however prefer to use the
// scope managers in
// `crux_wallet_provider_delegate_impl_helper_test_util.h` rather than these
// functions directly.
[[nodiscard]] base::AutoReset<base::OnceCallback<void(std::string_view)>*>
SetAccountCreationCallbackForTesting(
    base::OnceCallback<void(std::string_view)>* callback);

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_PROVIDER_DELEGATE_IMPL_HELPER_H_
