/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_CONFIRMATIONS_CONFIRMATION_INFO_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_CONFIRMATIONS_CONFIRMATION_INFO_H_

#include <optional>
#include <string>
#include <vector>

#include "base/time/time.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/reward/reward_info.h"
#include "crux/components/crux_ads/core/internal/account/user_data/user_data_info.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-shared.h"

namespace crux_ads {

struct ConfirmationInfo final {
  ConfirmationInfo();

  ConfirmationInfo(const ConfirmationInfo&);
  ConfirmationInfo& operator=(const ConfirmationInfo&);

  ConfirmationInfo(ConfirmationInfo&&) noexcept;
  ConfirmationInfo& operator=(ConfirmationInfo&&) noexcept;

  ~ConfirmationInfo();

  bool operator==(const ConfirmationInfo&) const = default;

  std::string transaction_id;
  std::string creative_instance_id;
  mojom::ConfirmationType type = mojom::ConfirmationType::kUndefined;
  mojom::AdType ad_type = mojom::AdType::kUndefined;
  std::optional<base::Time> created_at;
  std::optional<RewardInfo> reward;
  UserDataInfo user_data;
};

using ConfirmationList = std::vector<ConfirmationInfo>;

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_CONFIRMATIONS_CONFIRMATION_INFO_H_
