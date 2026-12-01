/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/subdivision/subdivision.h"

#include <string>

#include "crux/components/crux_ads/core/internal/common/subdivision/test/subdivision_observer_mock.h"
#include "crux/components/crux_ads/core/internal/common/subdivision/url_request/subdivision_url_request_builder_util.h"
#include "crux/components/crux_ads/core/internal/common/subdivision/url_request/test/subdivision_url_request_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/mock_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/prefs/pref_util.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/ntp_background_images/common/pref_names.h"
#include "net/http/http_status_code.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsSubdivisionTest : public test::TestBase {
 public:
  void SetUp() override {
    test::TestBase::SetUp();

    subdivision_ = std::make_unique<Subdivision>();
    subdivision_->AddObserver(&subdivision_observer_mock_);
  }

  void TearDown() override {
    subdivision_->RemoveObserver(&subdivision_observer_mock_);

    test::TestBase::TearDown();
  }

  void MockHttpOkUrlResponse(const std::string& country_code,
                             const std::string& subdivision_code) {
    const test::URLResponseMap url_responses = {
        {BuildSubdivisionUrlPath(),
         {{net::HTTP_OK, test::BuildSubdivisionUrlResponseBody(
                             country_code, subdivision_code)}}}};
    test::MockUrlResponses(ads_client_mock_, url_responses);
  }

 protected:
  std::unique_ptr<Subdivision> subdivision_;

  SubdivisionObserverMock subdivision_observer_mock_;
};

TEST_F(CruxAdsSubdivisionTest, OnDidInitializeAds) {
  // Arrange
  MockHttpOkUrlResponse(/*country_code=*/"US", /*subdivision_code=*/"CA");

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision("US-CA"));

  // Act
  ads_client_notifier_.NotifyDidInitializeAds();

  // Assert
  EXPECT_TRUE(HasPendingTasks());
}

TEST_F(CruxAdsSubdivisionTest, FetchIfUserJoinsCruxRewards) {
  // Arrange
  test::DisableCruxRewards();

  MockHttpOkUrlResponse(/*country_code=*/"US", /*subdivision_code=*/"CA");

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision);

  // Act & Assert
  SetProfileBooleanPref(crux_rewards::prefs::kEnabled, true);
}

TEST_F(CruxAdsSubdivisionTest, DoNotFetchIfUserHasNotJoinedCruxRewards) {
  // Arrange
  MockHttpOkUrlResponse(/*country_code=*/"US", /*subdivision_code=*/"CA");

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision).Times(0);

  // Act & Assert
  SetProfileBooleanPref(crux_rewards::prefs::kEnabled, false);
}

TEST_F(CruxAdsSubdivisionTest, DoNotFetchWhenNotificationAdsAreDisabled) {
  // Arrange
  MockHttpOkUrlResponse(/*country_code=*/"US", /*subdivision_code=*/"CA");

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision).Times(0);

  // Act & Assert
  SetProfileBooleanPref(prefs::kNotificationsEnabled, false);
}

TEST_F(CruxAdsSubdivisionTest, FetchWhenNotificationAdsAreEnabled) {
  // Arrange
  test::DisableAllAds();

  MockHttpOkUrlResponse(/*country_code=*/"US", /*subdivision_code=*/"CA");

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision);

  // Act & Assert
  SetProfileBooleanPref(prefs::kNotificationsEnabled, true);
}

TEST_F(CruxAdsSubdivisionTest, DoNotFetchWhenNewTabPageAdsAreDisabled) {
  // Arrange
  MockHttpOkUrlResponse(/*country_code=*/"US", /*subdivision_code=*/"CA");

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision).Times(0);

  // Act & Assert
  SetProfileBooleanPref(
      ntp_background_images::prefs::kNewTabPageShowBackgroundImage, false);
  SetProfileBooleanPref(prefs::kSponsoredEnabled, false);
}

TEST_F(CruxAdsSubdivisionTest, DoNotFetchWhenNewTabPageAdsAreEnabled) {
  // Arrange
  test::DisableAllAds();

  MockHttpOkUrlResponse(/*country_code=*/"US", /*subdivision_code=*/"CA");

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision).Times(0);

  // Act & Assert
  SetProfileBooleanPref(
      ntp_background_images::prefs::kNewTabPageShowBackgroundImage, true);
  SetProfileBooleanPref(prefs::kSponsoredEnabled, true);
}

TEST_F(CruxAdsSubdivisionTest, DoNotFetchWhenSponsoredAdsAreDisabled) {
  // Arrange
  MockHttpOkUrlResponse(/*country_code=*/"US", /*subdivision_code=*/"CA");

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision).Times(0);

  // Act & Assert
  SetProfileBooleanPref(prefs::kSponsoredEnabled, false);
}

TEST_F(CruxAdsSubdivisionTest, DoNotFetchWhenSponsoredAdsAreEnabled) {
  // Arrange
  test::DisableAllAds();

  MockHttpOkUrlResponse(/*country_code=*/"US", /*subdivision_code=*/"CA");

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision).Times(0);

  // Act & Assert
  SetProfileBooleanPref(prefs::kSponsoredEnabled, true);
}

TEST_F(CruxAdsSubdivisionTest,
       DoNotRetryIfHttpForbiddenUrlResponseStatusCode) {
  // Arrange
  const test::URLResponseMap url_responses = {
      {BuildSubdivisionUrlPath(),
       {{net::HTTP_FORBIDDEN,
         /*response_body=*/std::string(
             net::GetHttpReasonPhrase(net::HTTP_FORBIDDEN))}}}};
  test::MockUrlResponses(ads_client_mock_, url_responses);

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision).Times(0);

  ads_client_notifier_.NotifyDidInitializeAds();

  // Act
  FastForwardClockToNextPendingTask();

  // Assert
  EXPECT_TRUE(HasPendingTasks());
}

TEST_F(CruxAdsSubdivisionTest,
       RetryIfHttpInternalServerErrorResponseStatusCode) {
  // Arrange
  const test::URLResponseMap url_responses = {
      {BuildSubdivisionUrlPath(),
       {{net::HTTP_INTERNAL_SERVER_ERROR,
         /*response_body=*/std::string(
             net::GetHttpReasonPhrase(net::HTTP_INTERNAL_SERVER_ERROR))},
        {net::HTTP_OK,
         test::BuildSubdivisionUrlResponseBody(
             /*country_code=*/"US", /*subdivision_code=*/"CA")}}}};
  test::MockUrlResponses(ads_client_mock_, url_responses);

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision("US-CA"));

  ads_client_notifier_.NotifyDidInitializeAds();

  // Act
  FastForwardClockToNextPendingTask();

  // Assert
  EXPECT_TRUE(HasPendingTasks());
}

TEST_F(CruxAdsSubdivisionTest, RetryIfResponseBodyIsInvalid) {
  // Arrange
  const test::URLResponseMap url_responses = {
      {BuildSubdivisionUrlPath(), {{net::HTTP_OK, /*response_body=*/"{}"}}}};
  test::MockUrlResponses(ads_client_mock_, url_responses);

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision).Times(0);

  // Act
  ads_client_notifier_.NotifyDidInitializeAds();

  // Assert
  EXPECT_TRUE(HasPendingTasks());
}

TEST_F(CruxAdsSubdivisionTest, NoRegionSubdivisionCode) {
  // Arrange
  MockHttpOkUrlResponse(/*country_code=*/"US",
                        /*subdivision_code=*/"NO REGION");

  EXPECT_CALL(subdivision_observer_mock_,
              OnDidUpdateSubdivision("US-NO REGION"));

  // Act
  ads_client_notifier_.NotifyDidInitializeAds();

  // Assert
  EXPECT_TRUE(HasPendingTasks());
}

TEST_F(CruxAdsSubdivisionTest, EmptySubdivisionCode) {
  // Arrange
  MockHttpOkUrlResponse(/*country_code=*/"US", /*subdivision_code=*/"");

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision).Times(0);

  // Act
  ads_client_notifier_.NotifyDidInitializeAds();

  // Assert
  EXPECT_TRUE(HasPendingTasks());
}

TEST_F(CruxAdsSubdivisionTest, EmptyCountryCode) {
  // Arrange
  MockHttpOkUrlResponse(/*country_code=*/"", /*subdivision_code=*/"CA");

  EXPECT_CALL(subdivision_observer_mock_, OnDidUpdateSubdivision).Times(0);

  // Act
  ads_client_notifier_.NotifyDidInitializeAds();

  // Assert
  EXPECT_TRUE(HasPendingTasks());
}

}  // namespace crux_ads
