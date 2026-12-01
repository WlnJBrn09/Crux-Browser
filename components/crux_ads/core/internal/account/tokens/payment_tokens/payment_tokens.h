/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_TOKENS_PAYMENT_TOKENS_PAYMENT_TOKENS_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_TOKENS_PAYMENT_TOKENS_PAYMENT_TOKENS_H_

#include <cstddef>

#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/payment_token_info.h"

namespace crux_ads {

class PaymentTokens final {
 public:
  PaymentTokens();

  PaymentTokens(const PaymentTokens&) = delete;
  PaymentTokens& operator=(const PaymentTokens&) = delete;

  ~PaymentTokens();

  const PaymentTokenList& GetAllTokens() const;

  void SetTokens(const PaymentTokenList& payment_tokens);

  void AddTokens(const PaymentTokenList& payment_tokens);

  void RemoveTokens(const PaymentTokenList& payment_tokens);

  bool TokenExists(const PaymentTokenInfo& payment_token) const;

  size_t Count() const;

  bool IsEmpty() const;

 private:
  PaymentTokenList payment_tokens_;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_TOKENS_PAYMENT_TOKENS_PAYMENT_TOKENS_H_
