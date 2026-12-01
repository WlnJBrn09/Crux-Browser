/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_TX_SERVICE_OBSERVER_BASE_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_TX_SERVICE_OBSERVER_BASE_H_

#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_WALLET));
namespace crux_wallet {

class TxServiceObserverBase : public mojom::TxServiceObserver {
  void OnNewUnapprovedTx(mojom::TransactionInfoPtr tx_info) override {}
  void OnUnapprovedTxUpdated(mojom::TransactionInfoPtr tx_info) override {}
  void OnTransactionStatusChanged(mojom::TransactionInfoPtr tx_info) override {}
  void OnTxServiceReset() override {}
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_TX_SERVICE_OBSERVER_BASE_H_
