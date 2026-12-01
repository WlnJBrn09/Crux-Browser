/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_TOKENS_PAYMENT_TOKENS_TEST_PAYMENT_TOKENS_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_TOKENS_PAYMENT_TOKENS_TEST_PAYMENT_TOKENS_TEST_UTIL_H_

#include <cstddef>

#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/payment_token_info.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

class PaymentTokens;

namespace test {

PaymentTokens& GetPaymentTokens();
PaymentTokenList SetPaymentTokens(size_t count);

PaymentTokenInfo BuildPaymentToken(
    mojom::ConfirmationType mojom_confirmation_type,
    mojom::AdType mojom_ad_type);
PaymentTokenInfo BuildPaymentToken();
PaymentTokenList BuildPaymentTokens(size_t count);

}  // namespace test

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_TOKENS_PAYMENT_TOKENS_TEST_PAYMENT_TOKENS_TEST_UTIL_H_
