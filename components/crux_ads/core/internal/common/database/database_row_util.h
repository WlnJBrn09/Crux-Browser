/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_DATABASE_DATABASE_ROW_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_DATABASE_DATABASE_ROW_UTIL_H_

#include "base/containers/span.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"
#include "sql/statement.h"

namespace crux_ads::database {

[[nodiscard]] mojom::DBRowInfoPtr CreateRow(
    sql::Statement* statement,
    base::span<const mojom::DBBindColumnType> mojom_db_bind_column_types);

}  // namespace crux_ads::database

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_DATABASE_DATABASE_ROW_UTIL_H_
