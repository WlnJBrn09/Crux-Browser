/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REDEEM_PAYMENT_TOKENS_REDEEM_PAYMENT_TOKENS_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REDEEM_PAYMENT_TOKENS_REDEEM_PAYMENT_TOKENS_UTIL_H_

namespace base {
class Time;
class TimeDelta;
}  // namespace base

namespace crux_ads {

void SetNextTokenRedemptionAt(base::Time next_payment_token_redemption_at);
base::Time ScheduleNextTokenRedemptionAt();

base::TimeDelta CalculateDelayBeforeRedeemingTokens();

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REDEEM_PAYMENT_TOKENS_REDEEM_PAYMENT_TOKENS_UTIL_H_
