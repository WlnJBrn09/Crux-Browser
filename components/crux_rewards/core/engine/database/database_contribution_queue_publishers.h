/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_CONTRIBUTION_QUEUE_PUBLISHERS_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_CONTRIBUTION_QUEUE_PUBLISHERS_H_

#include <string>
#include <vector>

#include "crux/components/crux_rewards/core/engine/database/database_table.h"

namespace crux_rewards::internal {
namespace database {

class DatabaseContributionQueuePublishers : public DatabaseTable {
 public:
  explicit DatabaseContributionQueuePublishers(RewardsEngine& engine);
  ~DatabaseContributionQueuePublishers() override;

  void InsertOrUpdate(const std::string& id,
                      std::vector<mojom::ContributionQueuePublisherPtr> list,
                      ResultCallback callback);

  void GetRecordsByQueueId(const std::string& queue_id,
                           ContributionQueuePublishersListCallback callback);

 private:
  void OnGetRecordsByQueueId(ContributionQueuePublishersListCallback callback,
                             mojom::DBCommandResponsePtr response);
};

}  // namespace database
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_CONTRIBUTION_QUEUE_PUBLISHERS_H_
