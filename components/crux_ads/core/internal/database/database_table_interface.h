/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_DATABASE_DATABASE_TABLE_INTERFACE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_DATABASE_DATABASE_TABLE_INTERFACE_H_

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads::database {

class TableInterface {
 public:
  // Invoked to create a table in the database. This ensures that the necessary
  // structure is in place for storing and managing data.
  virtual void Create(
      const mojom::DBTransactionInfoPtr& mojom_db_transaction) = 0;

  // Invoked to migrate the database table to the given version.
  virtual void Migrate(const mojom::DBTransactionInfoPtr& mojom_db_transaction,
                       int to_version);

 protected:
  virtual ~TableInterface() = default;
};

}  // namespace crux_ads::database

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_DATABASE_DATABASE_TABLE_INTERFACE_H_
