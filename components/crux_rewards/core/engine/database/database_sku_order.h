/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SKU_ORDER_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SKU_ORDER_H_

#include <memory>
#include <string>
#include <vector>

#include "base/memory/weak_ptr.h"
#include "crux/components/crux_rewards/core/engine/database/database_sku_order_items.h"
#include "crux/components/crux_rewards/core/engine/database/database_table.h"

namespace crux_rewards::internal {
namespace database {

using GetSKUOrderCallback = base::OnceCallback<void(mojom::SKUOrderPtr)>;

class DatabaseSKUOrder : public DatabaseTable {
 public:
  explicit DatabaseSKUOrder(RewardsEngine& engine);
  ~DatabaseSKUOrder() override;

  void InsertOrUpdate(mojom::SKUOrderPtr info, ResultCallback callback);

  void UpdateStatus(const std::string& order_id,
                    mojom::SKUOrderStatus status,
                    ResultCallback callback);

  void GetRecord(const std::string& order_id, GetSKUOrderCallback callback);

  void GetRecordByContributionId(const std::string& contribution_id,
                                 GetSKUOrderCallback callback);

  void SaveContributionIdForSKUOrder(const std::string& order_id,
                                     const std::string& contribution_id,
                                     ResultCallback callback);

 private:
  void OnGetRecord(GetSKUOrderCallback callback,
                   mojom::DBCommandResponsePtr response);

  void OnGetRecordItems(mojom::SKUOrderPtr order,
                        GetSKUOrderCallback callback,
                        std::vector<mojom::SKUOrderItemPtr> list);

  DatabaseSKUOrderItems items_;
  base::WeakPtrFactory<DatabaseSKUOrder> weak_factory_{this};
};

}  // namespace database
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_SKU_ORDER_H_
