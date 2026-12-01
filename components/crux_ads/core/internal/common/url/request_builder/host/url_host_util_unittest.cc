/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/url/request_builder/host/url_host_util.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/url/request_builder/host/url_host_types.h"
#include "crux/components/crux_ads/core/internal/global_state/global_state.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsUrlHostUtilTest : public test::TestBase {};

TEST_F(CruxAdsUrlHostUtilTest, GetUrlHostReturnsStaticHost) {
  // Arrange
  ASSERT_TRUE(GlobalState::HasInstance());
  GlobalState::GetInstance()->CommandLineSwitches().environment_type =
      mojom::EnvironmentType::kProduction;

  // Act & Assert
  EXPECT_EQ("https://static.ads.brave.com", GetUrlHost(UrlHostType::kStatic));
}

TEST_F(CruxAdsUrlHostUtilTest, GetUrlHostReturnsGeoHost) {
  // Arrange
  ASSERT_TRUE(GlobalState::HasInstance());
  GlobalState::GetInstance()->CommandLineSwitches().environment_type =
      mojom::EnvironmentType::kProduction;

  // Act & Assert
  EXPECT_EQ("https://geo.ads.brave.com", GetUrlHost(UrlHostType::kGeo));
}

TEST_F(CruxAdsUrlHostUtilTest, GetUrlHostReturnsNonAnonymousHost) {
  // Arrange
  ASSERT_TRUE(GlobalState::HasInstance());
  GlobalState::GetInstance()->CommandLineSwitches().environment_type =
      mojom::EnvironmentType::kProduction;

  // Act & Assert
  EXPECT_EQ("https://mywallet.ads.brave.com",
            GetUrlHost(UrlHostType::kNonAnonymous));
}

TEST_F(CruxAdsUrlHostUtilTest, GetUrlHostReturnsAnonymousHost) {
  // Arrange
  ASSERT_TRUE(GlobalState::HasInstance());
  GlobalState::GetInstance()->CommandLineSwitches().environment_type =
      mojom::EnvironmentType::kProduction;

  // Act & Assert
  EXPECT_EQ("https://anonymous.ads.brave.com",
            GetUrlHost(UrlHostType::kAnonymous));
}

TEST_F(CruxAdsUrlHostUtilTest, GetUrlHostReturnsAnonymousSearchHost) {
  // Arrange
  ASSERT_TRUE(GlobalState::HasInstance());
  GlobalState::GetInstance()->CommandLineSwitches().environment_type =
      mojom::EnvironmentType::kProduction;

  // Act & Assert
  EXPECT_EQ("https://search.anonymous.ads.brave.com",
            GetUrlHost(UrlHostType::kAnonymousSearch));
}

}  // namespace crux_ads
