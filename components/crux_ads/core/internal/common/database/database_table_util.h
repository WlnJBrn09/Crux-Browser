/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_DATABASE_DATABASE_TABLE_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_DATABASE_DATABASE_TABLE_UTIL_H_

#include <string>
#include <vector>

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads::database {

void CreateTableIndex(const mojom::DBTransactionInfoPtr& mojom_db_transaction,
                      const std::string& table_name,
                      const std::vector<std::string>& columns);

void DropTableIndex(const mojom::DBTransactionInfoPtr& mojom_db_transaction,
                    const std::string& index_name);

void DropTable(const mojom::DBTransactionInfoPtr& mojom_db_transaction,
               const std::string& table_name);

void DeleteTable(const mojom::DBTransactionInfoPtr& mojom_db_transaction,
                 const std::string& table_name);

void CopyTableColumns(const mojom::DBTransactionInfoPtr& mojom_db_transaction,
                      const std::string& from,
                      const std::string& to,
                      const std::vector<std::string>& from_columns,
                      const std::vector<std::string>& to_columns,
                      bool should_drop);

void CopyTableColumns(const mojom::DBTransactionInfoPtr& mojom_db_transaction,
                      const std::string& from,
                      const std::string& to,
                      const std::vector<std::string>& columns,
                      bool should_drop);

void RenameTable(const mojom::DBTransactionInfoPtr& mojom_db_transaction,
                 const std::string& from,
                 const std::string& to);

}  // namespace crux_ads::database

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_DATABASE_DATABASE_TABLE_UTIL_H_
