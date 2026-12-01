/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/public/ad_units/ad_info.h"

#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsAdInfoTest : public test::TestBase {};

TEST_F(CruxAdsAdInfoTest, IsValid) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNotificationAd,
                                  /*use_random_uuids=*/true);

  // Act & Assert
  EXPECT_TRUE(ad.IsValid());
}

TEST_F(CruxAdsAdInfoTest, IsInvalid) {
  // Arrange
  const AdInfo ad;

  // Act & Assert
  EXPECT_FALSE(ad.IsValid());
}

}  // namespace crux_ads
