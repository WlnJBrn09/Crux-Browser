/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_rewards/core/engine/database/database_table.h"

#include "crux/components/crux_rewards/core/engine/rewards_engine.h"

namespace crux_rewards::internal::database {

DatabaseTable::DatabaseTable(RewardsEngine& engine) : engine_(engine) {}

DatabaseTable::~DatabaseTable() = default;

}  // namespace crux_rewards::internal::database
