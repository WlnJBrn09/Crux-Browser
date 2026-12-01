/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/run_loop.h"
#include "base/test/gmock_callback_support.h"
#include "base/test/mock_callback.h"
#include "base/test/scoped_feature_list.h"
#include "base/time/time.h"
#include "crux/components/crux_ads/core/internal/catalog/catalog_url_request_builder_util.h"
#include "crux/components/crux_ads/core/internal/common/test/mock_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/creatives/notification_ads/notification_ad_manager.h"
#include "crux/components/crux_ads/core/internal/serving/notification_ad_serving_feature.h"
#include "crux/components/crux_ads/core/internal/serving/notification_ad_serving_util.h"
#include "crux/components/crux_ads/core/internal/serving/permission_rules/test/permission_rules_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "crux/components/crux_ads/core/public/ads.h"
#include "net/http/http_status_code.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsNotificationAdIntegrationTest : public test::TestBase {
 public:
  CruxAdsNotificationAdIntegrationTest()
      : test::TestBase(/*is_integration_test=*/true) {}

 protected:
  void SetUpMocks() override {
    const test::URLResponseMap url_responses = {
        {BuildCatalogUrlPath(),
         {{net::HTTP_OK,
           /*response_body=*/"/catalog_with_notification_ad.json"}}}};
    test::MockUrlResponses(ads_client_mock_, url_responses);
  }

  void SimulateOpportunityToServeAd() {
    ads_client_notifier_.NotifyUserDidBecomeActive(
        /*idle_time=*/base::TimeDelta::Min(), /*screen_was_locked=*/false);
  }
};

TEST_F(CruxAdsNotificationAdIntegrationTest, ServeAd) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      {kNotificationAdServingFeature});

  test::ForcePermissionRules();

  // Act & Assert
  base::RunLoop run_loop;
  EXPECT_CALL(ads_client_mock_, ShowNotificationAd)
      .WillOnce(base::test::RunOnceClosure(run_loop.QuitClosure()));

  SimulateOpportunityToServeAd();
  run_loop.Run();
}

TEST_F(CruxAdsNotificationAdIntegrationTest,
       DoNotServeIfPermissionRulesAreDenied) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      {kNotificationAdServingFeature});

  // Act & Assert
  EXPECT_CALL(ads_client_mock_, ShowNotificationAd).Times(0);

  SimulateOpportunityToServeAd();
}

TEST_F(CruxAdsNotificationAdIntegrationTest,
       ShouldNotServeAtRegularIntervals) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      {kNotificationAdServingFeature});

  // Act & Assert
  EXPECT_FALSE(ShouldServeAdsAtRegularIntervals());
}

TEST_F(CruxAdsNotificationAdIntegrationTest, TriggerViewedEvent) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      {kNotificationAdServingFeature});

  test::ForcePermissionRules();

  base::RunLoop run_loop;
  EXPECT_CALL(ads_client_mock_, ShowNotificationAd)
      .WillOnce([&](mojom::NotificationAdInfoPtr ad) {
        ASSERT_TRUE(
            NotificationAdManager::GetInstance().Exists(ad->placement_id));

        // Act & Assert
        base::MockCallback<ResultCallback> callback;
        base::RunLoop ad_event_run_loop(
            base::RunLoop::Type::kNestableTasksAllowed);
        EXPECT_CALL(callback, Run(/*success=*/true))
            .WillOnce(
                base::test::RunOnceClosure(ad_event_run_loop.QuitClosure()));
        GetAds().TriggerNotificationAdEvent(
            ad->placement_id, mojom::NotificationAdEventType::kViewedImpression,
            callback.Get());
        ad_event_run_loop.Run();

        EXPECT_TRUE(
            NotificationAdManager::GetInstance().Exists(ad->placement_id));
        run_loop.Quit();
      });

  SimulateOpportunityToServeAd();
  run_loop.Run();
}

TEST_F(CruxAdsNotificationAdIntegrationTest, TriggerClickedEvent) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      {kNotificationAdServingFeature});

  test::ForcePermissionRules();

  base::RunLoop run_loop;
  EXPECT_CALL(ads_client_mock_, ShowNotificationAd)
      .WillOnce([&](mojom::NotificationAdInfoPtr ad) {
        ASSERT_TRUE(
            NotificationAdManager::GetInstance().Exists(ad->placement_id));

        // Act & Assert
        EXPECT_CALL(ads_client_mock_, CloseNotificationAd(ad->placement_id))
            .WillOnce(base::test::RunOnceClosure(run_loop.QuitClosure()));

        base::MockCallback<ResultCallback> callback;
        base::RunLoop ad_event_run_loop(
            base::RunLoop::Type::kNestableTasksAllowed);
        EXPECT_CALL(callback, Run(/*success=*/true))
            .WillOnce(
                base::test::RunOnceClosure(ad_event_run_loop.QuitClosure()));
        GetAds().TriggerNotificationAdEvent(
            ad->placement_id, mojom::NotificationAdEventType::kClicked,
            callback.Get());
        ad_event_run_loop.Run();

        EXPECT_FALSE(
            NotificationAdManager::GetInstance().Exists(ad->placement_id));
        run_loop.Quit();
      });

  SimulateOpportunityToServeAd();
  run_loop.Run();
}

TEST_F(CruxAdsNotificationAdIntegrationTest, TriggerDismissedEvent) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      {kNotificationAdServingFeature});

  test::ForcePermissionRules();

  base::RunLoop run_loop;
  EXPECT_CALL(ads_client_mock_, ShowNotificationAd)
      .WillOnce([&](mojom::NotificationAdInfoPtr ad) {
        ASSERT_TRUE(
            NotificationAdManager::GetInstance().Exists(ad->placement_id));

        // Act & Assert
        base::MockCallback<ResultCallback> callback;
        base::RunLoop ad_event_run_loop(
            base::RunLoop::Type::kNestableTasksAllowed);
        EXPECT_CALL(callback, Run(/*success=*/true))
            .WillOnce(
                base::test::RunOnceClosure(ad_event_run_loop.QuitClosure()));
        GetAds().TriggerNotificationAdEvent(
            ad->placement_id, mojom::NotificationAdEventType::kDismissed,
            callback.Get());
        ad_event_run_loop.Run();

        EXPECT_FALSE(
            NotificationAdManager::GetInstance().Exists(ad->placement_id));
        run_loop.Quit();
      });

  SimulateOpportunityToServeAd();
  run_loop.Run();
}

TEST_F(CruxAdsNotificationAdIntegrationTest, TriggerTimedOutEvent) {
  // Arrange
  const base::test::ScopedFeatureList scoped_feature_list(
      {kNotificationAdServingFeature});

  test::ForcePermissionRules();

  base::RunLoop run_loop;
  EXPECT_CALL(ads_client_mock_, ShowNotificationAd)
      .WillOnce([&](mojom::NotificationAdInfoPtr ad) {
        ASSERT_TRUE(
            NotificationAdManager::GetInstance().Exists(ad->placement_id));

        // Act & Assert
        base::MockCallback<ResultCallback> callback;
        base::RunLoop ad_event_run_loop(
            base::RunLoop::Type::kNestableTasksAllowed);
        EXPECT_CALL(callback, Run(/*success=*/true))
            .WillOnce(
                base::test::RunOnceClosure(ad_event_run_loop.QuitClosure()));
        GetAds().TriggerNotificationAdEvent(
            ad->placement_id, mojom::NotificationAdEventType::kTimedOut,
            callback.Get());
        ad_event_run_loop.Run();

        EXPECT_FALSE(
            NotificationAdManager::GetInstance().Exists(ad->placement_id));
        run_loop.Quit();
      });

  SimulateOpportunityToServeAd();
  run_loop.Run();
}

}  // namespace crux_ads
