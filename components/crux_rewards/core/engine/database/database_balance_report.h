/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_BALANCE_REPORT_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_BALANCE_REPORT_H_

#include <vector>

#include "crux/components/crux_rewards/core/engine/database/database_table.h"

namespace crux_rewards::internal {
namespace database {

class DatabaseBalanceReport : public DatabaseTable {
 public:
  explicit DatabaseBalanceReport(RewardsEngine& engine);
  ~DatabaseBalanceReport() override;

  void InsertOrUpdate(mojom::BalanceReportInfoPtr info,
                      ResultCallback callback);

  void InsertOrUpdateList(std::vector<mojom::BalanceReportInfoPtr> list,
                          ResultCallback callback);

  void SetAmount(mojom::ActivityMonth month,
                 int year,
                 mojom::ReportType type,
                 double amount,
                 ResultCallback callback);

  void GetRecord(mojom::ActivityMonth month,
                 int year,
                 mojom::RewardsEngine::GetBalanceReportCallback callback);

  void GetAllRecords(GetBalanceReportListCallback callback);

  void DeleteAllRecords(ResultCallback callback);

 private:
  void OnGetRecord(mojom::RewardsEngine::GetBalanceReportCallback callback,
                   mojom::DBCommandResponsePtr response);

  void OnGetAllRecords(GetBalanceReportListCallback callback,
                       mojom::DBCommandResponsePtr response);
};

}  // namespace database
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_DATABASE_BALANCE_REPORT_H_
