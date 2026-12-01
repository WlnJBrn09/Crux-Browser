/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/diagnostics/entries/new_tab_page_ads_shown_diagnostic_entry.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/diagnostics/diagnostic_entry_types.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds.*

namespace crux_ads {

class CruxAdsNewTabPageAdsShownDiagnosticEntryTest : public test::TestBase {};

TEST_F(CruxAdsNewTabPageAdsShownDiagnosticEntryTest, IsEnabled) {
  // Arrange
  const NewTabPageAdsShownDiagnosticEntry diagnostic_entry;

  // Act & Assert
  EXPECT_EQ(DiagnosticEntryType::kNewTabPageAdsShown,
            diagnostic_entry.GetType());
  EXPECT_EQ("New tab page ads shown", diagnostic_entry.GetName());
  EXPECT_EQ("true", diagnostic_entry.GetValue());
}

TEST_F(CruxAdsNewTabPageAdsShownDiagnosticEntryTest,
       IsDisabledWhenNewTabPageBackgroundImagesAreDisabled) {
  // Arrange
  test::DisableNewTabPageBackgroundImages();

  const NewTabPageAdsShownDiagnosticEntry diagnostic_entry;

  // Act & Assert
  EXPECT_EQ(DiagnosticEntryType::kNewTabPageAdsShown,
            diagnostic_entry.GetType());
  EXPECT_EQ("New tab page ads shown", diagnostic_entry.GetName());
  EXPECT_EQ("false", diagnostic_entry.GetValue());
}

TEST_F(CruxAdsNewTabPageAdsShownDiagnosticEntryTest,
       IsDisabledWhenSponsoredAdsAreDisabled) {
  // Arrange
  test::DisableSponsoredAds();

  const NewTabPageAdsShownDiagnosticEntry diagnostic_entry;

  // Act & Assert
  EXPECT_EQ(DiagnosticEntryType::kNewTabPageAdsShown,
            diagnostic_entry.GetType());
  EXPECT_EQ("New tab page ads shown", diagnostic_entry.GetName());
  EXPECT_EQ("false", diagnostic_entry.GetValue());
}

}  // namespace crux_ads
