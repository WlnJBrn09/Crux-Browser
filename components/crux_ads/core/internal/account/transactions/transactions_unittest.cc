/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/transactions/transactions.h"

#include "base/test/mock_callback.h"
#include "base/test/test_future.h"
#include "crux/components/crux_ads/core/internal/account/transactions/test/transactions_test_util.h"
#include "crux/components/crux_ads/core/internal/account/transactions/transaction_info.h"
#include "crux/components/crux_ads/core/internal/account/transactions/transactions_database_table.h"
#include "crux/components/crux_ads/core/internal/account/transactions/transactions_database_util.h"
#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsTransactionsTest : public test::TestBase {};

TEST_F(CruxAdsTransactionsTest, Add) {
  // Arrange
  base::MockCallback<AddTransactionCallback> add_transaction_callback;
  EXPECT_CALL(add_transaction_callback,
              Run(/*success=*/true, /*transaction=*/::testing::_));

  // Act
  const TransactionInfo transaction =
      AddTransaction(test::kCreativeInstanceId, test::kSegment, /*value=*/0.01,
                     mojom::AdType::kNotificationAd,
                     mojom::ConfirmationType::kViewedImpression,
                     add_transaction_callback.Get());

  // Assert
  base::test::TestFuture<bool, TransactionList> test_future;
  const database::table::Transactions database_table;
  database_table.GetForDateRange(
      /*from_time=*/test::DistantPast(),
      /*to_time=*/test::DistantFuture(),
      test_future.GetCallback<bool, const TransactionList&>());
  const auto [success, transactions] = test_future.Take();
  EXPECT_TRUE(success);
  EXPECT_THAT(transactions, ::testing::ElementsAre(transaction));
}

TEST_F(CruxAdsTransactionsTest, GetForDateRange) {
  // Arrange
  AdvanceClockTo(test::TimeFromString("31 August 2019"));

  const TransactionInfo transaction_1 = test::BuildUnreconciledTransaction(
      /*value=*/0.01, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kViewedImpression,
      /*use_random_uuids=*/true);

  AdvanceClockTo(
      test::TimeFromUTCString("11 September 2019"));  // A legendary moment.

  const TransactionInfo transaction_2 = test::BuildUnreconciledTransaction(
      /*value=*/0.0, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kDismissed,
      /*use_random_uuids=*/true);

  const TransactionInfo transaction_3 = test::BuildUnreconciledTransaction(
      /*value=*/0.0, mojom::AdType::kNotificationAd,
      mojom::ConfirmationType::kClicked,
      /*use_random_uuids=*/true);

  database::SaveTransactions({transaction_1, transaction_2, transaction_3});

  // Act & Assert
  base::test::TestFuture<bool, TransactionList> test_future;
  GetTransactionsForDateRange(
      /*from_time=*/test::Now(),
      /*to_time=*/test::DistantFuture(),
      test_future.GetCallback<bool, const TransactionList&>());
  const auto [success, transactions] = test_future.Take();
  EXPECT_TRUE(success);
  EXPECT_THAT(transactions,
              ::testing::ElementsAre(transaction_2, transaction_3));
}

}  // namespace crux_ads
