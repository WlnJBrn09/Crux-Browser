/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_MOCK_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_MOCK_H_

#include <string>
#include <vector>

#include "crux/components/crux_rewards/core/engine/database/database.h"
#include "crux/components/crux_rewards/core/engine/rewards_callbacks.h"
#include "testing/gmock/include/gmock/gmock.h"

namespace crux_rewards::internal {
namespace database {

class MockDatabase : public Database {
 public:
  explicit MockDatabase(RewardsEngine& engine);

  ~MockDatabase() override;

  MOCK_METHOD2(GetContributionInfo,
               void(const std::string& contribution_id,
                    GetContributionInfoCallback callback));

  MOCK_METHOD2(GetSpendableUnblindedTokensByBatchTypes,
               void(const std::vector<mojom::CredsBatchType>& batch_types,
                    GetUnblindedTokenListCallback callback));
};

}  // namespace database
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_MOCK_H_
