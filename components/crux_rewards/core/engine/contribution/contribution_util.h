/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CONTRIBUTION_CONTRIBUTION_UTIL_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CONTRIBUTION_CONTRIBUTION_UTIL_H_

#include <string>

#include "crux/components/crux_rewards/core/mojom/rewards.mojom.h"

namespace crux_rewards::internal {
namespace contribution {

mojom::ReportType GetReportTypeFromRewardsType(const mojom::RewardsType type);

mojom::ContributionProcessor GetProcessor(const std::string& wallet_type);

std::string GetNextProcessor(const std::string& current_processor);

bool HaveEnoughFundsToContribute(double* amount,
                                 const bool partial,
                                 const double balance);

int32_t GetVotesFromAmount(const double amount);

}  // namespace contribution
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_CONTRIBUTION_CONTRIBUTION_UTIL_H_
