/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_MIGRATION_MIGRATION_V38_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_MIGRATION_MIGRATION_V38_H_

namespace crux_rewards::internal::database::migration {

// Migration 38 adds a date/time column to the monthly contribution table in
// order to trigger contributions based on the date/time that the monthly
// contribution was set, rather than a "master" next contribution time.
inline constexpr char v38[] = R"sql(
  ALTER TABLE recurring_donation ADD COLUMN next_contribution_at TIMESTAMP;
)sql";

}  // namespace crux_rewards::internal::database::migration

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_DATABASE_MIGRATION_MIGRATION_V38_H_
