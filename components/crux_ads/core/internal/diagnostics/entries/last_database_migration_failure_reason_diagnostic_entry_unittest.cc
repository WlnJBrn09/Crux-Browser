/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/diagnostics/entries/last_database_migration_failure_reason_diagnostic_entry.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/diagnostics/diagnostic_entry_types.h"

// pnpm test crux_unit_tests --filter=CruxAds.*

namespace crux_ads {

class CruxAdsLastDatabaseMigrationFailureReasonDiagnosticEntryTest
    : public test::TestBase {};

TEST_F(CruxAdsLastDatabaseMigrationFailureReasonDiagnosticEntryTest,
       NoMigrationFailureThisSession) {
  // Arrange
  const LastDatabaseMigrationFailureReasonDiagnosticEntry diagnostic_entry;

  // Act & Assert
  EXPECT_EQ(DiagnosticEntryType::kLastDatabaseMigrationFailureReason,
            diagnostic_entry.GetType());
  EXPECT_EQ("Last migration failure reason", diagnostic_entry.GetName());
  EXPECT_EQ("None", diagnostic_entry.GetValue());
}

}  // namespace crux_ads
