/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_data/fixed/segment_user_data.h"

#include <string_view>

#include "crux/components/crux_ads/core/internal/account/transactions/transaction_info.h"
#include "crux/components/crux_ads/core/internal/settings/settings.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

namespace crux_ads {

namespace {
constexpr std::string_view kSegmentKey = "segment";
}  // namespace

base::DictValue BuildSegmentUserData(const TransactionInfo& transaction) {
  if (!UserHasJoinedCruxRewards()) {
    return {};
  }

  if (transaction.ad_type == mojom::AdType::kSearchResultAd) {
    // Unsupported ad type.
    return {};
  }

  if (transaction.segment.empty()) {
    // Invalid segment.
    return {};
  }

  return base::DictValue().Set(kSegmentKey, transaction.segment);
}

}  // namespace crux_ads
