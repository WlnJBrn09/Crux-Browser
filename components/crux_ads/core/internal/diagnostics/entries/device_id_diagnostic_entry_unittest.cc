/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/diagnostics/entries/device_id_diagnostic_entry.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_environment_util.h"
#include "crux/components/crux_ads/core/internal/diagnostics/diagnostic_entry_types.h"

// pnpm test crux_unit_tests --filter=CruxAds.*

namespace crux_ads {

class CruxAdsDeviceIdDiagnosticEntryTest : public test::TestBase {};

TEST_F(CruxAdsDeviceIdDiagnosticEntryTest, GetValue) {
  // Arrange
  test::SetUpDeviceId();

  const DeviceIdDiagnosticEntry diagnostic_entry;

  // Act & Assert
  EXPECT_EQ(DiagnosticEntryType::kDeviceId, diagnostic_entry.GetType());
  EXPECT_EQ("Device ID", diagnostic_entry.GetName());
  EXPECT_EQ(test::kDeviceId, diagnostic_entry.GetValue());
}

}  // namespace crux_ads
