/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/diagnostics/entries/last_database_migration_failure_reason_diagnostic_entry.h"

#include <optional>

#include "crux/components/crux_ads/core/internal/database/database_manager.h"

namespace crux_ads {

namespace {
constexpr char kName[] = "Last migration failure reason";
constexpr char kNone[] = "None";
}  // namespace

DiagnosticEntryType LastDatabaseMigrationFailureReasonDiagnosticEntry::GetType()
    const {
  return DiagnosticEntryType::kLastDatabaseMigrationFailureReason;
}

std::string LastDatabaseMigrationFailureReasonDiagnosticEntry::GetName() const {
  return kName;
}

std::string LastDatabaseMigrationFailureReasonDiagnosticEntry::GetValue()
    const {
  const std::optional<std::string>& reason =
      DatabaseManager::GetInstance().GetLastMigrationFailureReason();
  return reason.value_or(kNone);
}

}  // namespace crux_ads
