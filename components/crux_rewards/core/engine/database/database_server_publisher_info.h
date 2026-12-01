/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SERVER_PUBLISHER_INFO_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SERVER_PUBLISHER_INFO_H_

#include <string>

#include "base/memory/weak_ptr.h"
#include "crux/components/crux_rewards/core/engine/database/database_server_publisher_banner.h"
#include "crux/components/crux_rewards/core/engine/database/database_table.h"

namespace crux_rewards::internal {
namespace database {

class DatabaseServerPublisherInfo : public DatabaseTable {
 public:
  explicit DatabaseServerPublisherInfo(RewardsEngine& engine);
  ~DatabaseServerPublisherInfo() override;

  void InsertOrUpdate(const mojom::ServerPublisherInfo& server_info,
                      ResultCallback callback);

  void GetRecord(const std::string& publisher_key,
                 GetServerPublisherInfoCallback callback);

  void DeleteExpiredRecords(int64_t max_age_seconds, ResultCallback callback);

 private:
  void OnGetRecordBanner(const std::string& publisher_key,
                         GetServerPublisherInfoCallback callback,
                         mojom::PublisherBannerPtr banner);

  void OnGetRecord(GetServerPublisherInfoCallback callback,
                   const std::string& publisher_key,
                   mojom::PublisherBannerPtr banner,
                   mojom::DBCommandResponsePtr response);

  void OnExpiredRecordsSelected(ResultCallback callback,
                                mojom::DBCommandResponsePtr response);

  DatabaseServerPublisherBanner banner_;
  base::WeakPtrFactory<DatabaseServerPublisherInfo> weak_factory_{this};
};

}  // namespace database
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SERVER_PUBLISHER_INFO_H_
