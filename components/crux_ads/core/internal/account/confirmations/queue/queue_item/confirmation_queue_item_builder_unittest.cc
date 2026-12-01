/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/confirmations/queue/queue_item/confirmation_queue_item_builder.h"

#include "crux/components/crux_ads/core/internal/account/confirmations/non_reward/test/non_reward_confirmation_test_util.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/queue/queue_item/confirmation_queue_item_info.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/reward/test/reward_confirmation_test_util.h"
#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/test/confirmation_tokens_test_util.h"
#include "crux/components/crux_ads/core/internal/account/tokens/test/token_generator_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConfirmationQueueItemBuilderTest : public test::TestBase {};

TEST_F(CruxAdsConfirmationQueueItemBuilderTest,
       BuildRewardConfirmationQueueItem) {
  // Arrange
  test::MockTokenGenerator(/*count=*/1);
  test::RefillConfirmationTokens(/*count=*/1);

  std::optional<ConfirmationInfo> confirmation =
      test::BuildRewardConfirmation(/*use_random_uuids=*/false);
  ASSERT_TRUE(confirmation);

  // Act
  const ConfirmationQueueItemInfo confirmation_queue_item =
      BuildConfirmationQueueItem(*confirmation, /*process_at=*/test::Now());

  // Assert
  EXPECT_THAT(confirmation_queue_item,
              ::testing::FieldsAre(*confirmation, /*process_at*/ test::Now(),
                                   /*retry_count*/ 0));
}

TEST_F(CruxAdsConfirmationQueueItemBuilderTest,
       BuildNonRewardConfirmationQueueItem) {
  // Arrange
  test::DisableCruxRewards();

  std::optional<ConfirmationInfo> confirmation =
      test::BuildNonRewardConfirmation(/*use_random_uuids=*/false);
  ASSERT_TRUE(confirmation);

  // Act
  const ConfirmationQueueItemInfo confirmation_queue_item =
      BuildConfirmationQueueItem(*confirmation, /*process_at=*/test::Now());

  // Assert
  EXPECT_THAT(confirmation_queue_item,
              ::testing::FieldsAre(*confirmation, /*process_at*/ test::Now(),
                                   /*retry_count*/ 0));
}

}  // namespace crux_ads
