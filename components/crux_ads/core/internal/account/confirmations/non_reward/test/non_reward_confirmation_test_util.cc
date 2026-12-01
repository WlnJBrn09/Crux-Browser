/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/confirmations/non_reward/test/non_reward_confirmation_test_util.h"

#include "base/check.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/confirmation_info.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/non_reward/non_reward_confirmation_util.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/reward/reward_confirmation_util.h"
#include "crux/components/crux_ads/core/internal/account/transactions/test/transactions_test_util.h"
#include "crux/components/crux_ads/core/internal/account/transactions/transaction_info.h"
#include "crux/components/crux_ads/core/internal/settings/settings.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

namespace crux_ads::test {

std::optional<ConfirmationInfo> BuildNonRewardConfirmation(
    bool use_random_uuids) {
  CHECK(!UserHasJoinedCruxRewards());

  const TransactionInfo transaction = BuildUnreconciledTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression, use_random_uuids);
  return BuildNonRewardConfirmation(transaction, /*user_data=*/{});
}

}  // namespace crux_ads::test
