/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_MIGRATION_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_MIGRATION_H_

#include <string>

#include "base/memory/raw_ref.h"
#include "crux/components/crux_rewards/core/engine/rewards_callbacks.h"

namespace crux_rewards::internal {
class RewardsEngine;

namespace database {

class DatabaseMigration {
 public:
  explicit DatabaseMigration(RewardsEngine& engine);
  ~DatabaseMigration();

  void Start(uint32_t table_version, ResultCallback callback);

  static void SetTargetVersionForTesting(uint32_t version);

 private:
  void GenerateCommand(mojom::DBTransaction* transaction,
                       const std::string& query);

  void RunDBTransactionCallback(ResultCallback callback,
                                uint32_t start_version,
                                int migrated_version,
                                mojom::DBCommandResponsePtr response);

  const raw_ref<RewardsEngine> engine_;
  static uint32_t test_target_version_;
};

}  // namespace database
}  // namespace crux_rewards::internal
#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_MIGRATION_H_
