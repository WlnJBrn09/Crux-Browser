/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_CONTRIBUTION_INFO_PUBLISHERS_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_CONTRIBUTION_INFO_PUBLISHERS_H_

#include <string>
#include <vector>

#include "crux/components/crux_rewards/core/engine/database/database_table.h"

namespace crux_rewards::internal {
namespace database {

class DatabaseContributionInfoPublishers : public DatabaseTable {
 public:
  explicit DatabaseContributionInfoPublishers(RewardsEngine& engine);
  ~DatabaseContributionInfoPublishers() override;

  void InsertOrUpdate(mojom::DBTransaction* transaction,
                      mojom::ContributionInfoPtr info);

  void GetRecordByContributionList(
      const std::vector<std::string>& contribution_ids,
      ContributionPublisherListCallback callback);

  void GetContributionPublisherPairList(
      const std::vector<std::string>& contribution_ids,
      ContributionPublisherPairListCallback callback);

  void UpdateContributedAmount(const std::string& contribution_id,
                               const std::string& publisher_key,
                               ResultCallback callback);

 private:
  void OnGetRecordByContributionList(ContributionPublisherListCallback callback,
                                     mojom::DBCommandResponsePtr response);

  void OnGetContributionPublisherInfoMap(
      ContributionPublisherPairListCallback callback,
      mojom::DBCommandResponsePtr response);
};

}  // namespace database
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_CONTRIBUTION_INFO_PUBLISHERS_H_
