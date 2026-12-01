/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_data/fixed/rotating_hash_user_data_util.h"

#include "crux/components/crux_ads/core/internal/account/transactions/test/transactions_test_util.h"
#include "crux/components/crux_ads/core/internal/account/transactions/transaction_info.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/test_environment_util.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsRotatingHashUserDataUtilTest : public test::TestBase {};

TEST_F(CruxAdsRotatingHashUserDataUtilTest,
       DoNotBuildRotatingHashIfMissingDeviceId) {
  // Arrange
  AdvanceClockTo(test::TimeFromUTCString("2 June 2022 11:00"));

  const TransactionInfo transaction = test::BuildUnreconciledTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression,
      /*use_random_uuids=*/false);

  // Act & Assert
  EXPECT_FALSE(BuildRotatingHash(transaction));
}

TEST_F(CruxAdsRotatingHashUserDataUtilTest, BuildRotatingHash) {
  // Arrange
  test::SetUpDeviceId();

  AdvanceClockTo(test::TimeFromUTCString("2 June 2022 11:00"));

  const TransactionInfo transaction = test::BuildUnreconciledTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression,
      /*use_random_uuids=*/false);

  // Act & Assert
  EXPECT_EQ("j9D7eKSoPLYNfxkG2Mx+SbgKJ9hcKg1QwDB8B5qxlpk=",
            BuildRotatingHash(transaction));
}

TEST_F(CruxAdsRotatingHashUserDataUtilTest,
       BuildRotatingHashIfWithinSameHour) {
  // Arrange
  test::SetUpDeviceId();

  const TransactionInfo transaction = test::BuildUnreconciledTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression,
      /*use_random_uuids=*/false);

  AdvanceClockTo(test::TimeFromUTCString("2 June 2022 11:00"));

  std::optional<std::string> rotating_hash_before =
      BuildRotatingHash(transaction);
  ASSERT_TRUE(rotating_hash_before);

  AdvanceClockBy(base::Hours(1) - base::Milliseconds(1));

  // Act & Assert
  EXPECT_EQ(rotating_hash_before, BuildRotatingHash(transaction));
}

TEST_F(CruxAdsRotatingHashUserDataUtilTest,
       BuildRotatingHashForDifferentHours) {
  // Arrange
  test::SetUpDeviceId();

  const TransactionInfo transaction = test::BuildUnreconciledTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression,
      /*use_random_uuids=*/false);

  AdvanceClockTo(test::TimeFromUTCString("2 June 2022 11:00"));

  std::optional<std::string> rotating_hash_before =
      BuildRotatingHash(transaction);
  ASSERT_TRUE(rotating_hash_before);

  AdvanceClockBy(base::Hours(1));

  // Act & Assert
  EXPECT_NE(rotating_hash_before, BuildRotatingHash(transaction));
}

TEST_F(CruxAdsRotatingHashUserDataUtilTest,
       BuildRotatingHashForSameHourButDifferentDay) {
  // Arrange
  test::SetUpDeviceId();

  const TransactionInfo transaction = test::BuildUnreconciledTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression,
      /*use_random_uuids=*/false);

  std::optional<std::string> rotating_hash_before =
      BuildRotatingHash(transaction);
  ASSERT_TRUE(rotating_hash_before);

  AdvanceClockBy(base::Days(1));

  // Act & Assert
  EXPECT_NE(rotating_hash_before, BuildRotatingHash(transaction));
}

}  // namespace crux_ads
