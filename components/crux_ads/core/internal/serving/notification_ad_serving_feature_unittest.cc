/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/notification_ad_serving_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsNotificationAdServingFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kNotificationAdServingFeature));
}

TEST(CruxAdsNotificationAdServingFeatureTest, NotificationAdServingVersion) {
  // Act & Assert
  EXPECT_EQ(2, kNotificationAdServingVersion.Get());
}

TEST(CruxAdsNotificationAdServingFeatureTest, ServeFirstNotificationAdAfter) {
  // Act & Assert
  EXPECT_EQ(base::Minutes(2), kServeFirstNotificationAdAfter.Get());
}

TEST(CruxAdsNotificationAdServingFeatureTest,
     MinimumDelayBeforeServingNotificationAd) {
  // Act & Assert
  EXPECT_EQ(base::Minutes(1), kMinimumDelayBeforeServingNotificationAd.Get());
}

TEST(CruxAdsNotificationAdServingFeatureTest,
     RetryServingNotificationAdAfter) {
  // Act & Assert
  EXPECT_EQ(base::Minutes(2), kRetryServingNotificationAdAfter.Get());
}

}  // namespace crux_ads
