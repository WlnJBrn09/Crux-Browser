/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_engagement/conversions/actions/conversion_action_types_util.h"

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

TEST(CruxAdsConversionActionTypesUtilTest, ToViewThroughConversionActionType) {
  // Act & Assert
  EXPECT_EQ(ConversionActionType::kViewThrough,
            ToConversionActionType(mojom::ConfirmationType::kViewedImpression));
}

TEST(CruxAdsConversionActionTypesUtilTest,
     ToClickThroughConversionActionType) {
  // Act & Assert
  EXPECT_EQ(ConversionActionType::kClickThrough,
            ToConversionActionType(mojom::ConfirmationType::kClicked));
}

TEST(CruxAdsConversionActionTypesUtilTest,
     StringToViewThroughConversionActionType) {
  // Act & Assert
  EXPECT_EQ(ConversionActionType::kViewThrough, ToConversionActionType("view"));
}

TEST(CruxAdsConversionActionTypesUtilTest,
     StringToClickThroughConversionActionType) {
  // Act & Assert
  EXPECT_EQ(ConversionActionType::kClickThrough,
            ToConversionActionType("click"));
}

TEST(CruxAdsConversionActionTypesUtilTest,
     ViewThroughConversionActionTypeToString) {
  // Act & Assert
  EXPECT_EQ("view", ToString(ConversionActionType::kViewThrough));
}

TEST(CruxAdsConversionActionTypesUtilTest,
     ClickThroughConversionActionTypeToString) {
  // Act & Assert
  EXPECT_EQ("click", ToString(ConversionActionType::kClickThrough));
}

}  // namespace crux_ads
