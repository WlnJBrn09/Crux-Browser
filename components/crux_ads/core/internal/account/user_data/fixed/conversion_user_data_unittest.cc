/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_data/fixed/conversion_user_data.h"

#include "base/test/values_test_util.h"
#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/ad_event_builder.h"
#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/ad_event_info.h"
#include "crux/components/crux_ads/core/internal/user_engagement/conversions/conversion/conversion_builder.h"
#include "crux/components/crux_ads/core/internal/user_engagement/conversions/conversion/conversion_info.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "crux/components/crux_ads/core/public/ad_units/ad_info.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConversionUserDataBuilderTest : public test::TestBase {};

TEST_F(CruxAdsConversionUserDataBuilderTest, BuildConversionUserData) {
  // Arrange
  const AdInfo ad = test::BuildAd(mojom::AdType::kNotificationAd,
                                  /*use_random_uuids=*/false);
  const AdEventInfo ad_event =
      BuildAdEvent(ad, mojom::ConfirmationType::kViewedImpression,
                   /*created_at=*/test::Now());
  const ConversionInfo conversion = BuildConversion(ad_event);

  // Act & Assert
  EXPECT_EQ(base::test::ParseJsonDict(
                R"JSON(
                    {
                      "conversion": [
                        {
                          "action": "view"
                        }
                      ]
                    })JSON"),
            BuildConversionUserData(conversion));
}

}  // namespace crux_ads
