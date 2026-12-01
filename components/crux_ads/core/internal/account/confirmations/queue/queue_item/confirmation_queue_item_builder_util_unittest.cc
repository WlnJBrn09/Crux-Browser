/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/confirmations/queue/queue_item/confirmation_queue_item_builder_util.h"

#include "base/time/time.h"
#include "crux/components/crux_ads/core/internal/common/random/test/scoped_rand_time_delta_with_jitter_for_testing.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConfirmationQueueItemBuilderUtilTest : public test::TestBase {};

TEST_F(CruxAdsConfirmationQueueItemBuilderUtilTest,
       RetryProcessingConfirmationAfter) {
  // Arrange
  const test::ScopedRandTimeDeltaWithJitterForTesting
      scoped_rand_time_delta_with_jitter(base::Seconds(7));

  // Act
  const base::TimeDelta retry_processing_confirmation_after =
      RetryProcessingConfirmationAfter();

  // Assert
  EXPECT_EQ(base::Seconds(7), retry_processing_confirmation_after);
}

}  // namespace crux_ads
