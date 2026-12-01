/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_ACTION_CONTEXT_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_ACTION_CONTEXT_H_

#include <string>

#include "base/memory/raw_ref.h"
#include "crux/components/crux_wallet/browser/internal/orchard_sync_state.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/zcash_utils.h"

namespace crux_wallet {

class ZCashRpc;

// Basic context required by most orchard-related operations.
struct ZCashActionContext {
  ZCashActionContext(
      ZCashRpc& zcash_rpc,
      const std::optional<OrchardAddrRawPart>& account_internal_addr,
      OrchardSyncState::SequenceBound& sync_state,
      const mojom::AccountIdPtr& account_id);
  ~ZCashActionContext();
  raw_ref<ZCashRpc> zcash_rpc;
  std::optional<OrchardAddrRawPart> account_internal_addr;
  raw_ref<OrchardSyncState::SequenceBound> sync_state;
  ZCashActionContext(ZCashActionContext&) = delete;
  ZCashActionContext& operator=(ZCashActionContext&) = delete;
  ZCashActionContext& operator=(ZCashActionContext&&);
  ZCashActionContext(ZCashActionContext&&);
  mojom::AccountIdPtr account_id;
  std::string chain_id;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ZCASH_ZCASH_ACTION_CONTEXT_H_
