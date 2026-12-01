/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_DATABASE_DATABASE_TRANSACTION_CALLBACK_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_DATABASE_DATABASE_TRANSACTION_CALLBACK_H_

#include "base/functional/callback_forward.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

using RunDBTransactionCallback = base::OnceCallback<void(
    mojom::DBTransactionResultInfoPtr mojom_db_transaction_result)>;

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_DATABASE_DATABASE_TRANSACTION_CALLBACK_H_
