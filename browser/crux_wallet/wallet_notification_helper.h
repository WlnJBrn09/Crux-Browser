/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_WALLET_NOTIFICATION_HELPER_H_
#define CRUX_BROWSER_CRUX_WALLET_WALLET_NOTIFICATION_HELPER_H_

namespace content {
class BrowserContext;
}  // namespace content

namespace crux_wallet {

class TxService;

void RegisterWalletNotificationService(content::BrowserContext* context,
                                       TxService* service);

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_WALLET_NOTIFICATION_HELPER_H_
