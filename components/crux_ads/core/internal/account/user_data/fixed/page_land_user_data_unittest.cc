/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_data/fixed/page_land_user_data.h"

#include "base/test/values_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"
#include "net/http/http_status_code.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsPageLandUserDataTest : public test::TestBase {};

TEST_F(CruxAdsPageLandUserDataTest,
       BuildPageLandUserDataForHttpInformationalResponseStatusCodeClass) {
  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "httpResponseStatus": "1xx"
                    })JSON"),
            BuildPageLandUserData(net::HTTP_SWITCHING_PROTOCOLS));
}

TEST_F(CruxAdsPageLandUserDataTest,
       BuildPageLandUserDataForHttpSuccessfulResponseStatusCodeClass) {
  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "httpResponseStatus": "2xx"
                    })JSON"),
            BuildPageLandUserData(net::HTTP_IM_USED));
}

TEST_F(CruxAdsPageLandUserDataTest,
       BuildPageLandUserDataForHttpRedirectionMessageStatusCodeClass) {
  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "httpResponseStatus": "3xx"
                    })JSON"),
            BuildPageLandUserData(net::HTTP_MOVED_PERMANENTLY));
}

TEST_F(CruxAdsPageLandUserDataTest,
       BuildPageLandUserDataForHttpClientErrorResponseStatusCode) {
  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "httpResponseStatus": "404"
                    })JSON"),
            BuildPageLandUserData(net::HTTP_NOT_FOUND));
}

TEST_F(CruxAdsPageLandUserDataTest,
       BuildPageLandUserDataForHttpClientErrorResponseStatusCodeClass) {
  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "httpResponseStatus": "4xx"
                    })JSON"),
            BuildPageLandUserData(net::HTTP_UPGRADE_REQUIRED));
}

TEST_F(
    CruxAdsPageLandUserDataTest,
    BuildPageLandUserDataForPrivacyPreservingHttpServerErrorResponseStatusCode) {
  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "httpResponseStatus": "500"
                    })JSON"),
            BuildPageLandUserData(net::HTTP_INTERNAL_SERVER_ERROR));
}

TEST_F(
    CruxAdsPageLandUserDataTest,
    BuildPageLandUserDataForPrivacyPreservingHttpServerErrorResponseStatusCodeClass) {
  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "httpResponseStatus": "5xx"
                    })JSON"),
            BuildPageLandUserData(net::HTTP_LOOP_DETECTED));
}

TEST_F(
    CruxAdsPageLandUserDataTest,
    DoNotBuildPageLandUserDataForHttpResponseStatusErrorPageForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
  EXPECT_THAT(BuildPageLandUserData(net::HTTP_NOT_FOUND), ::testing::IsEmpty());
}

}  // namespace crux_ads
