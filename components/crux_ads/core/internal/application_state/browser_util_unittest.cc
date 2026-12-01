/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/application_state/browser_util.h"

#include "crux/components/crux_ads/core/internal/application_state/test/fake_browser_version.h"
#include "crux/components/crux_ads/core/internal/common/test/profile_pref_value_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/prefs/pref_util.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAdsBrowserUtil*

namespace crux_ads {

class CruxAdsBrowserUtilTest : public test::TestBase {};

TEST_F(CruxAdsBrowserUtilTest, BrowserWasNotUpgradedWhenVersionHasNotChanged) {
  // Arrange
  fake_browser_version_.SetNumber(test::kDefaultBrowserVersionNumber);
  test::SetProfileStringPrefValue(prefs::kBrowserVersionNumber,
                                  test::kDefaultBrowserVersionNumber);

  // Act & Assert
  EXPECT_FALSE(WasBrowserUpgraded());
}

TEST_F(CruxAdsBrowserUtilTest, BrowserWasUpgradedWhenVersionChanges) {
  // Arrange
  test::SetProfileStringPrefValue(prefs::kBrowserVersionNumber, "1.0.0.0");
  fake_browser_version_.SetNumber("1.33.7.42");

  // Act
  EXPECT_TRUE(WasBrowserUpgraded());

  // Assert
  EXPECT_EQ("1.33.7.42", GetProfileStringPref(prefs::kBrowserVersionNumber));
}

}  // namespace crux_ads
