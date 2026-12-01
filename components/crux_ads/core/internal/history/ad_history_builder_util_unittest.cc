/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/history/ad_history_builder_util.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/internal/creatives/notification_ads/notification_ad_builder.h"
#include "crux/components/crux_ads/core/internal/creatives/notification_ads/test/creative_notification_ad_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "crux/components/crux_ads/core/public/ad_units/notification_ad/notification_ad_info.h"
#include "crux/components/crux_ads/core/public/history/ad_history_item_info.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsAdHistoryBuilderUtilTest : public test::TestBase {};

TEST_F(CruxAdsAdHistoryBuilderUtilTest, BuildAdHistoryItem) {
  // Arrange
  const CreativeNotificationAdInfo creative_ad =
      test::BuildCreativeNotificationAd(/*use_random_uuids=*/true);
  const NotificationAdInfo ad = BuildNotificationAd(creative_ad);

  // Act
  const AdHistoryItemInfo ad_history_item = BuildAdHistoryItem(
      ad, mojom::ConfirmationType::kViewedImpression, ad.title, ad.body);

  // Assert
  EXPECT_THAT(ad_history_item,
              ::testing::FieldsAre(
                  /*created_at*/ test::Now(), ad.type,
                  mojom::ConfirmationType::kViewedImpression, ad.placement_id,
                  ad.creative_instance_id, ad.creative_set_id, ad.campaign_id,
                  ad.advertiser_id, ad.segment, ad.title,
                  /*description*/ ad.body, ad.target_url));
}

}  // namespace crux_ads
