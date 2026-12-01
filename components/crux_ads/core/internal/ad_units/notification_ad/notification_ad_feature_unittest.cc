/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/public/ad_units/notification_ad/notification_ad_feature.h"

#include "base/feature_list.h"
#include "base/time/time.h"
#include "build/build_config.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsNotificationAdFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kNotificationAdFeature));
}

TEST(CruxAdsNotificationAdFeatureTest, NotificationAdTimeout) {
  // Act & Assert
#if !BUILDFLAG(IS_ANDROID) && !BUILDFLAG(IS_IOS)
  EXPECT_EQ(base::Minutes(2), kNotificationAdTimeout.Get());
#else
  EXPECT_EQ(base::Seconds(30), kNotificationAdTimeout.Get());
#endif  // !BUILDFLAG(IS_ANDROID) && !BUILDFLAG(IS_IOS)
}

TEST(CruxAdsNotificationAdFeatureTest, DefaultNotificationAdsPerHour) {
  // Act & Assert
  EXPECT_EQ(10, kDefaultNotificationAdsPerHour.Get());
}

TEST(CruxAdsNotificationAdFeatureTest, MaximumNotificationAdsPerDay) {
  // Act & Assert
  EXPECT_EQ(100U, kMaximumNotificationAdsPerDay.Get());
}

}  // namespace crux_ads
