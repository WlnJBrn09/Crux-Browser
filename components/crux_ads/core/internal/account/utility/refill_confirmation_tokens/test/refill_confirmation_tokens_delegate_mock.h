/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REFILL_CONFIRMATION_TOKENS_TEST_REFILL_CONFIRMATION_TOKENS_DELEGATE_MOCK_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REFILL_CONFIRMATION_TOKENS_TEST_REFILL_CONFIRMATION_TOKENS_DELEGATE_MOCK_H_

#include <cstddef>
#include <string>

#include "crux/components/crux_ads/core/internal/account/utility/refill_confirmation_tokens/refill_confirmation_tokens_delegate.h"
#include "testing/gmock/include/gmock/gmock.h"

namespace crux_ads {

class RefillConfirmationTokensDelegateMock
    : public RefillConfirmationTokensDelegate {
 public:
  RefillConfirmationTokensDelegateMock();

  RefillConfirmationTokensDelegateMock(
      const RefillConfirmationTokensDelegateMock&) = delete;
  RefillConfirmationTokensDelegateMock& operator=(
      const RefillConfirmationTokensDelegateMock&) = delete;

  ~RefillConfirmationTokensDelegateMock() override;

  MOCK_METHOD(void, OnWillRefillConfirmationTokens, (size_t));
  MOCK_METHOD(void, OnDidRefillConfirmationTokens, ());
  MOCK_METHOD(void, OnFailedToRefillConfirmationTokens, (bool));
  MOCK_METHOD(void, OnWillRetryRefillingConfirmationTokens, (base::Time));
  MOCK_METHOD(void, OnDidRetryRefillingConfirmationTokens, ());

  MOCK_METHOD(void,
              OnCaptchaRequiredToRefillConfirmationTokens,
              (const std::string&));
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REFILL_CONFIRMATION_TOKENS_TEST_REFILL_CONFIRMATION_TOKENS_DELEGATE_MOCK_H_
