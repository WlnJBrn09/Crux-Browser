/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_UNBLINDED_TOKEN_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_UNBLINDED_TOKEN_H_

#include <string>
#include <vector>

#include "crux/components/crux_rewards/core/engine/database/database_table.h"

namespace crux_rewards::internal {
namespace database {

using GetUnblindedTokenListCallback =
    base::OnceCallback<void(std::vector<mojom::UnblindedTokenPtr>)>;

class DatabaseUnblindedToken : public DatabaseTable {
 public:
  explicit DatabaseUnblindedToken(RewardsEngine& engine);
  ~DatabaseUnblindedToken() override;

  void InsertOrUpdateList(std::vector<mojom::UnblindedTokenPtr> list,
                          ResultCallback callback);

  void GetSpendableRecords(GetUnblindedTokenListCallback callback);

  void MarkRecordListAsSpent(const std::vector<std::string>& ids,
                             mojom::RewardsType redeem_type,
                             const std::string& redeem_id,
                             ResultCallback callback);

  void MarkRecordListAsReserved(const std::vector<std::string>& ids,
                                const std::string& redeem_id,
                                ResultCallback callback);

  void MarkRecordListAsSpendable(const std::string& redeem_id,
                                 ResultCallback callback);

  void GetReservedRecordList(const std::string& redeem_id,
                             GetUnblindedTokenListCallback callback);

  void GetSpendableRecordListByBatchTypes(
      const std::vector<mojom::CredsBatchType>& batch_types,
      GetUnblindedTokenListCallback callback);

 private:
  void OnGetRecords(GetUnblindedTokenListCallback callback,
                    mojom::DBCommandResponsePtr response);

  void OnMarkRecordListAsReserved(ResultCallback callback,
                                  size_t expected_row_count,
                                  mojom::DBCommandResponsePtr response);
};

}  // namespace database
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_UNBLINDED_TOKEN_H_
