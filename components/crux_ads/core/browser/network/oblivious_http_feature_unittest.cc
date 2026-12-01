/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/browser/network/oblivious_http_feature.h"

#include "base/feature_list.h"
#include "base/time/time.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsObliviousHttpFeatureTest, IsEnabled) {
  EXPECT_TRUE(base::FeatureList::IsEnabled(kAdsObliviousHttpFeature));
}

TEST(CruxAdsObliviousHttpFeatureTest, ShouldSupport) {
  EXPECT_TRUE(kShouldSupportOhttp.Get());
}

TEST(CruxAdsObliviousHttpFeatureTest, TimeoutDuration) {
  EXPECT_EQ(base::Seconds(3), kOhttpTimeoutDuration.Get());
}

TEST(CruxAdsObliviousHttpFeatureTest, KeyConfigExpiresAfter) {
  EXPECT_EQ(base::Days(3), kOhttpKeyConfigExpiresAfter.Get());
}

TEST(CruxAdsObliviousHttpFeatureTest, InitialKeyConfigBackoffDelay) {
  EXPECT_EQ(base::Minutes(5), kOhttpKeyConfigInitialBackoffDelay.Get());
}

TEST(CruxAdsObliviousHttpFeatureTest, MaxKeyConfigBackoffDelay) {
  EXPECT_EQ(base::Days(1), kOhttpKeyConfigMaxBackoffDelay.Get());
}

}  // namespace crux_ads
