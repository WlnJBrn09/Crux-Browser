/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/diagnostics/entries/catalog_id_diagnostic_entry.h"

#include "crux/components/crux_ads/core/internal/catalog/catalog_util.h"
#include "crux/components/crux_ads/core/internal/catalog/test/catalog_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/diagnostics/diagnostic_entry_types.h"

// pnpm test crux_unit_tests --filter=CruxAds.*

namespace crux_ads {

class CruxAdsCatalogIdDiagnosticEntryTest : public test::TestBase {};

TEST_F(CruxAdsCatalogIdDiagnosticEntryTest, CatalogId) {
  // Arrange
  SetCatalogId(test::kCatalogId);

  const CatalogIdDiagnosticEntry diagnostic_entry;

  // Act & Assert
  EXPECT_EQ(DiagnosticEntryType::kCatalogId, diagnostic_entry.GetType());
  EXPECT_EQ("Catalog ID", diagnostic_entry.GetName());
  EXPECT_EQ(test::kCatalogId, diagnostic_entry.GetValue());
}

TEST_F(CruxAdsCatalogIdDiagnosticEntryTest, EmptyCatalogId) {
  // Arrange
  const CatalogIdDiagnosticEntry diagnostic_entry;

  // Act & Assert
  EXPECT_EQ(DiagnosticEntryType::kCatalogId, diagnostic_entry.GetType());
  EXPECT_EQ("Catalog ID", diagnostic_entry.GetName());
  EXPECT_EQ("N/A", diagnostic_entry.GetValue());
}

}  // namespace crux_ads
