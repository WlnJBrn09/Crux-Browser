/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/targeting/behavioral/purchase_intent/purchase_intent_feature.h"

#include "base/feature_list.h"
#include "base/time/time.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsPurchaseIntentFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kPurchaseIntentFeature));
}

TEST(CruxAdsPurchaseIntentFeatureTest, PurchaseIntentResourceVersion) {
  // Act & Assert
  EXPECT_EQ(1, kPurchaseIntentResourceVersion.Get());
}

TEST(CruxAdsPurchaseIntentFeatureTest, PurchaseIntentThreshold) {
  // Act & Assert
  EXPECT_EQ(3, kPurchaseIntentThreshold.Get());
}

TEST(CruxAdsPurchaseIntentFeatureTest, PurchaseIntentTimeWindow) {
  // Act & Assert
  EXPECT_EQ(base::Days(7), kPurchaseIntentTimeWindow.Get());
}

}  // namespace crux_ads
