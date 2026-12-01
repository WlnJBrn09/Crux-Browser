/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_engagement/conversions/conversions_feature.h"

#include "base/feature_list.h"
#include "base/time/time.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsConversionsFeatureTest, IsEnabled) {
  // Act & Assert
  EXPECT_TRUE(base::FeatureList::IsEnabled(kConversionsFeature));
}

TEST(CruxAdsConversionsFeatureTest, ConversionResourceVersion) {
  // Act & Assert
  EXPECT_EQ(1, kConversionResourceVersion.Get());
}

TEST(CruxAdsConversionsFeatureTest, HtmlMetaTagConversionIdPattern) {
  // Act & Assert
  EXPECT_EQ(R"~(<meta.*name="ad-conversion-id".*content="([-a-zA-Z0-9]*)".*>)~",
            kHtmlMetaTagConversionIdPattern.Get());
}

TEST(CruxAdsConversionsFeatureTest, AdEventsTimeWindow) {
  // Act & Assert
  EXPECT_EQ(base::Days(30), kAdEventsTimeWindow.Get());
}

}  // namespace crux_ads
