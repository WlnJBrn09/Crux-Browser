/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/transactions/reconciled_transactions_util.h"

#include "crux/components/crux_ads/core/internal/account/transactions/test/transactions_test_util.h"
#include "crux/components/crux_ads/core/internal/account/transactions/transaction_info.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsReconciledTransactionsUtilTest : public test::TestBase {};

TEST_F(CruxAdsReconciledTransactionsUtilTest,
       DidNotReconcileTransactionsThisMonthForNoTransactions) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("5 November 2020"));

  // Act & Assert
  EXPECT_FALSE(DidReconcileTransactionsThisMonth(/*transactions=*/{}));
}

TEST_F(CruxAdsReconciledTransactionsUtilTest,
       DidNotReconcileTransactionsPreviousMonthForNoTransactions) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("5 November 2020"));

  // Act & Assert
  EXPECT_FALSE(DidReconcileTransactionsPreviousMonth(/*transactions=*/{}));
}

TEST_F(CruxAdsReconciledTransactionsUtilTest, DidReconcileTransaction) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("5 November 2020"));

  const TransactionInfo transaction = test::BuildTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression, /*reconciled_at=*/test::Now(),
      /*use_random_uuids=*/true);

  // Act & Assert
  EXPECT_TRUE(DidReconcileTransaction(transaction));
}

TEST_F(CruxAdsReconciledTransactionsUtilTest, DidNotReconcileTransaction) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("5 November 2020"));

  const TransactionInfo transaction = test::BuildUnreconciledTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression,
      /*use_random_uuids=*/true);

  // Act & Assert
  EXPECT_FALSE(DidReconcileTransaction(transaction));
}

TEST_F(CruxAdsReconciledTransactionsUtilTest,
       DidReconcileTransactionWithinDateRange) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("5 November 2020"));

  const TransactionInfo transaction = test::BuildTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression, /*reconciled_at=*/test::Now(),
      /*use_random_uuids=*/true);

  // Act & Assert
  EXPECT_TRUE(DidReconcileTransactionWithinDateRange(
      transaction, /*from_time=*/test::DistantPast(), /*to_time=*/test::Now()));
}

TEST_F(CruxAdsReconciledTransactionsUtilTest,
       DidNotReconcileTransactionWhenBeforeDateRange) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("5 November 2020"));

  const TransactionInfo transaction = test::BuildTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression, /*reconciled_at=*/test::Now(),
      /*use_random_uuids=*/true);

  // Act & Assert
  EXPECT_FALSE(DidReconcileTransactionWithinDateRange(
      transaction, /*from_time=*/test::Now() + base::Milliseconds(1),
      /*to_time=*/test::DistantFuture()));
}

TEST_F(CruxAdsReconciledTransactionsUtilTest,
       DidNotReconcileTransactionWhenAfterDateRange) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("5 November 2020"));

  const TransactionInfo transaction = test::BuildTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression, /*reconciled_at=*/test::Now(),
      /*use_random_uuids=*/true);

  // Act & Assert
  EXPECT_FALSE(DidReconcileTransactionWithinDateRange(
      transaction, /*from_time=*/test::DistantPast(),
      /*to_time=*/test::Now() - base::Milliseconds(1)));
}

}  // namespace crux_ads
