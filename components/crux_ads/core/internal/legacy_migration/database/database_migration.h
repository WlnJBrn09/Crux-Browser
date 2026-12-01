/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_LEGACY_MIGRATION_DATABASE_DATABASE_MIGRATION_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_LEGACY_MIGRATION_DATABASE_DATABASE_MIGRATION_H_

#include "crux/components/crux_ads/core/internal/common/database/database_transaction_callback.h"

namespace crux_ads::database {

void MigrateFromVersion(int from_version, RunDBTransactionCallback callback);

}  // namespace crux_ads::database

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_LEGACY_MIGRATION_DATABASE_DATABASE_MIGRATION_H_
