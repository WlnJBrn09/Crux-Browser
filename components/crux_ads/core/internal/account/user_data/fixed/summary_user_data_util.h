/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_USER_DATA_FIXED_SUMMARY_USER_DATA_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_USER_DATA_FIXED_SUMMARY_USER_DATA_UTIL_H_

#include "base/containers/flat_map.h"
#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/payment_token_info.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

using ConfirmationTypeBucketMap =
    base::flat_map<mojom::ConfirmationType, /*count*/ int>;
using AdTypeBucketMap =
    base::flat_map<mojom::AdType, ConfirmationTypeBucketMap>;

AdTypeBucketMap BuildAdTypeBuckets(const PaymentTokenList& payment_tokens);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_USER_DATA_FIXED_SUMMARY_USER_DATA_UTIL_H_
