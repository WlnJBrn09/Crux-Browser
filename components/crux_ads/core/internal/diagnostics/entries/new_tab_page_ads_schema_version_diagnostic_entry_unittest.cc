/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/diagnostics/entries/new_tab_page_ads_schema_version_diagnostic_entry.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/diagnostics/diagnostic_entry_types.h"

// pnpm test crux_unit_tests --filter=CruxAds.*

namespace crux_ads {

class CruxAdsNewTabPageAdsSchemaVersionDiagnosticEntryTest
    : public test::TestBase {};

TEST_F(CruxAdsNewTabPageAdsSchemaVersionDiagnosticEntryTest,
       GetValueForNoSchemaVersion) {
  // Arrange
  const NewTabPageAdsSchemaVersionDiagnosticEntry diagnostic_entry;

  // Act & Assert
  EXPECT_EQ(DiagnosticEntryType::kNewTabPageAdsSchemaVersion,
            diagnostic_entry.GetType());
  EXPECT_EQ("New Tab Page Ads Schema Version", diagnostic_entry.GetName());
  EXPECT_EQ("N/A", diagnostic_entry.GetValue());
}

TEST_F(CruxAdsNewTabPageAdsSchemaVersionDiagnosticEntryTest,
       GetValueForSchemaVersion) {
  // Arrange
  const NewTabPageAdsSchemaVersionDiagnosticEntry diagnostic_entry(
      /*schema_version=*/1);

  // Act & Assert
  EXPECT_EQ("1", diagnostic_entry.GetValue());
}

}  // namespace crux_ads
