/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SKU_ORDER_ITEMS_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SKU_ORDER_ITEMS_H_

#include <memory>
#include <string>
#include <vector>

#include "crux/components/crux_rewards/core/engine/database/database_table.h"

namespace crux_rewards::internal {
namespace database {

using GetSKUOrderItemsCallback =
    base::OnceCallback<void(std::vector<mojom::SKUOrderItemPtr>)>;

class DatabaseSKUOrderItems : public DatabaseTable {
 public:
  explicit DatabaseSKUOrderItems(RewardsEngine& engine);
  ~DatabaseSKUOrderItems() override;

  void InsertOrUpdateList(mojom::DBTransaction* transaction,
                          std::vector<mojom::SKUOrderItemPtr> list);

  void GetRecordsByOrderId(const std::string& order_id,
                           GetSKUOrderItemsCallback callback);

 private:
  void OnGetRecordsByOrderId(GetSKUOrderItemsCallback callback,
                             mojom::DBCommandResponsePtr response);
};

}  // namespace database
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SKU_ORDER_ITEMS_H_
