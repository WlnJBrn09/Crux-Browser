/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SERVER_PUBLISHER_BANNER_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SERVER_PUBLISHER_BANNER_H_

#include <map>
#include <string>

#include "base/memory/weak_ptr.h"
#include "crux/components/crux_rewards/core/engine/database/database_server_publisher_links.h"
#include "crux/components/crux_rewards/core/engine/database/database_table.h"

namespace crux_rewards::internal {
namespace database {

class DatabaseServerPublisherBanner : public DatabaseTable {
 public:
  explicit DatabaseServerPublisherBanner(RewardsEngine& engine);
  ~DatabaseServerPublisherBanner() override;

  void InsertOrUpdate(mojom::DBTransaction* transaction,
                      const mojom::ServerPublisherInfo& server_info);

  void DeleteRecords(mojom::DBTransaction* transaction,
                     const std::string& publisher_key_list);

  void GetRecord(const std::string& publisher_key,
                 GetPublisherBannerCallback callback);

 private:
  void OnGetRecord(GetPublisherBannerCallback callback,
                   const std::string& publisher_key,
                   mojom::DBCommandResponsePtr response);

  void OnGetRecordLinks(const mojom::PublisherBanner& banner,
                        GetPublisherBannerCallback callback,
                        const std::map<std::string, std::string>& links);

  DatabaseServerPublisherLinks links_;
  base::WeakPtrFactory<DatabaseServerPublisherBanner> weak_factory_{this};
};

}  // namespace database
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SERVER_PUBLISHER_BANNER_H_
