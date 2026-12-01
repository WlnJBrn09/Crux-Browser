/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_data/fixed/created_at_timestamp_user_data.h"

#include <string_view>

#include "base/check.h"
#include "crux/components/crux_ads/core/internal/account/transactions/transaction_info.h"
#include "crux/components/crux_ads/core/internal/common/time/time_formatting_util.h"
#include "crux/components/crux_ads/core/internal/settings/settings.h"

namespace crux_ads {

namespace {
constexpr std::string_view kCreatedAtTimestampKey = "createdAtTimestamp";
}  // namespace

base::DictValue BuildCreatedAtTimestampUserData(
    const TransactionInfo& transaction) {
  CHECK(transaction.IsValid());

  if (!UserHasJoinedCruxRewards()) {
    return {};
  }

  return base::DictValue().Set(
      kCreatedAtTimestampKey,
      TimeToPrivacyPreservingIso8601(*transaction.created_at));
}

}  // namespace crux_ads
