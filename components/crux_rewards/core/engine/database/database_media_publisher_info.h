/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_MEDIA_PUBLISHER_INFO_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_MEDIA_PUBLISHER_INFO_H_

#include <string>

#include "crux/components/crux_rewards/core/engine/database/database_table.h"

namespace crux_rewards::internal {
namespace database {

class DatabaseMediaPublisherInfo : public DatabaseTable {
 public:
  explicit DatabaseMediaPublisherInfo(RewardsEngine& engine);
  ~DatabaseMediaPublisherInfo() override;

  void InsertOrUpdate(const std::string& media_key,
                      const std::string& publisher_key,
                      ResultCallback callback);

  void GetRecord(const std::string& media_key, PublisherInfoCallback callback);

 private:
  void OnGetRecord(PublisherInfoCallback callback,
                   mojom::DBCommandResponsePtr response);
};

}  // namespace database
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_MEDIA_PUBLISHER_INFO_H_
