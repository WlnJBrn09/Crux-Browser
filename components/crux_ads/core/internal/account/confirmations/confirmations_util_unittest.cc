/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/confirmations/confirmations_util.h"

#include <optional>

#include "crux/components/crux_ads/core/internal/account/confirmations/confirmation_info.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/non_reward/test/non_reward_confirmation_test_util.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/queue/confirmation_queue_database_table.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/queue/queue_item/test/confirmation_queue_item_test_util.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/reward/reward_confirmation_util.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/reward/test/reward_confirmation_test_util.h"
#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/test/confirmation_tokens_test_util.h"
#include "crux/components/crux_ads/core/internal/account/tokens/test/token_generator_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConfirmationsUtilTest : public test::TestBase {
 protected:
  database::table::ConfirmationQueue confirmation_queue_database_table_;
};

TEST_F(CruxAdsConfirmationsUtilTest, IsRewardConfirmationValid) {
  // Arrange
  test::MockTokenGenerator(/*count=*/1);
  test::RefillConfirmationTokens(/*count=*/1);

  std::optional<ConfirmationInfo> confirmation =
      test::BuildRewardConfirmation(/*use_random_uuids=*/false);
  ASSERT_TRUE(confirmation);

  // Act & Assert
  EXPECT_TRUE(IsValid(*confirmation));
}

TEST_F(CruxAdsConfirmationsUtilTest, IsNonRewardConfirmationValid) {
  // Arrange
  test::DisableCruxRewards();

  std::optional<ConfirmationInfo> confirmation =
      test::BuildNonRewardConfirmation(/*use_random_uuids=*/false);
  ASSERT_TRUE(confirmation);

  // Act & Assert
  EXPECT_TRUE(IsValid(*confirmation));
}

TEST_F(CruxAdsConfirmationsUtilTest, IsConfirmationNotValid) {
  // Arrange
  const ConfirmationInfo confirmation;

  // Act & Assert
  EXPECT_FALSE(IsValid(confirmation));
}

}  // namespace crux_ads
