/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/permission_rules/catalog_permission_rule.h"

#include "crux/components/crux_ads/core/internal/catalog/catalog_url_request_builder_util.h"
#include "crux/components/crux_ads/core/internal/catalog/catalog_util.h"
#include "crux/components/crux_ads/core/internal/common/test/mock_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "net/http/http_status_code.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsCatalogPermissionRuleIntegrationTest : public test::TestBase {
 public:
  CruxAdsCatalogPermissionRuleIntegrationTest()
      : test::TestBase(/*is_integration_test=*/true) {}

 protected:
  void SetUpMocks() override {
    const test::URLResponseMap url_responses = {
        {BuildCatalogUrlPath(),
         {{net::HTTP_OK, /*response_body=*/"/catalog.json"}}}};
    test::MockUrlResponses(ads_client_mock_, url_responses);
  }
};

TEST_F(CruxAdsCatalogPermissionRuleIntegrationTest, ShouldAllow) {
  // Act & Assert
  EXPECT_TRUE(HasCatalogPermission());
}

TEST_F(CruxAdsCatalogPermissionRuleIntegrationTest,
       ShouldAllowIfCatalogWasLastUpdated23HoursAnd59MinutesAgo) {
  // Arrange
  AdvanceClockBy(base::Days(1) - base::Milliseconds(1));

  // Act & Assert
  EXPECT_TRUE(HasCatalogPermission());
}

TEST_F(CruxAdsCatalogPermissionRuleIntegrationTest,
       ShouldNotAllowIfCatalogWasLastUpdated1DayAgo) {
  // Arrange
  AdvanceClockBy(base::Days(1));

  // Act & Assert
  EXPECT_FALSE(HasCatalogPermission());
}

TEST_F(CruxAdsCatalogPermissionRuleIntegrationTest,
       ShouldNotAllowIfCatalogDoesNotExist) {
  // Arrange
  SetCatalogVersion(0);

  // Act & Assert
  EXPECT_FALSE(HasCatalogPermission());
}

}  // namespace crux_ads
