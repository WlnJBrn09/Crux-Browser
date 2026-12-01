/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/public/common/locale/locale_util.h"

#include "crux/components/crux_ads/core/internal/common/locale/test/fake_locale.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsLocaleUtilTest, CurrentLanguageCode) {
  // Arrange
  test::FakeLocale fake_locale;
  fake_locale.SetLanguageCode("en");

  // Act & Assert
  EXPECT_EQ("en", CurrentLanguageCode());
}

TEST(CruxAdsLocaleUtilTest, CurrentCountryCode) {
  // Arrange
  test::FakeLocale fake_locale;
  fake_locale.SetCountryCode("KY");

  // Act & Assert
  EXPECT_EQ("KY", CurrentCountryCode());
}

}  // namespace crux_ads
