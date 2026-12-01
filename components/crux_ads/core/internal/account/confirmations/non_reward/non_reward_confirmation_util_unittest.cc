/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/confirmations/non_reward/non_reward_confirmation_util.h"

#include <string_view>

#include "base/check.h"
#include "base/test/values_test_util.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/confirmation_info.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/user_data_builder/confirmation_user_data_builder.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/user_data_builder/test/confirmation_user_data_builder_test_util.h"
#include "crux/components/crux_ads/core/internal/account/transactions/test/transaction_test_constants.h"
#include "crux/components/crux_ads/core/internal/account/transactions/test/transactions_test_util.h"
#include "crux/components/crux_ads/core/internal/account/transactions/transaction_info.h"
#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsNonRewardConfirmationUtilTest : public test::TestBase {
 protected:
  void SetUp() override {
    test::TestBase::SetUp();

    test::MockConfirmationUserData();
  }
};

TEST_F(CruxAdsNonRewardConfirmationUtilTest, BuildNonRewardConfirmation) {
  // Arrange
  test::DisableCruxRewards();

  const TransactionInfo transaction = test::BuildUnreconciledTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression,
      /*use_random_uuids=*/false);

  // Act
  std::optional<ConfirmationInfo> confirmation =
      BuildNonRewardConfirmation(transaction, /*user_data=*/{});
  ASSERT_TRUE(confirmation);

  // Assert
  UserDataInfo expected_user_data;
  expected_user_data.fixed = base::test::ParseJsonDict(
      R"JSON(
          {
            "buildChannel": "release",
            "platform": "windows",
            "countryCode": "US",
            "versionNumber": "1.2.0.0"
          })JSON");

  EXPECT_THAT(
      *confirmation,
      ::testing::FieldsAre(test::kTransactionId, test::kCreativeInstanceId,
                           mojom::ConfirmationType::kViewedImpression,
                           mojom::AdType::kNotificationAd,
                           /*created_at*/ test::Now(),
                           /*reward*/ std::nullopt, expected_user_data));
}

TEST_F(CruxAdsNonRewardConfirmationUtilTest,
       DoNotBuildNonRewardConfirmationWithInvalidTransaction) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
#if CHECK_WILL_STREAM()
  constexpr std::string_view kFailureLog = "Check failed: transaction.IsValid*";
#else
  constexpr std::string_view kFailureLog = ".*";
#endif
  EXPECT_DEATH_IF_SUPPORTED(BuildNonRewardConfirmation(/*transaction=*/{},
                                                       /*user_data=*/{}),
                            kFailureLog);
}

TEST_F(CruxAdsNonRewardConfirmationUtilTest,
       DoNotBuildNonRewardConfirmationForRewardsUser) {
  // Arrange
  const TransactionInfo transaction = test::BuildUnreconciledTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression,
      /*use_random_uuids=*/false);

  // Act & Assert
#if CHECK_WILL_STREAM()
  constexpr std::string_view kFailureLog =
      "Check failed: !UserHasJoinedCruxRewardsAndConnectedWallet*";
#else
  constexpr std::string_view kFailureLog = ".*";
#endif
  EXPECT_DEATH_IF_SUPPORTED(BuildNonRewardConfirmation(transaction,
                                                       /*user_data=*/{}),
                            kFailureLog);
}

}  // namespace crux_ads
