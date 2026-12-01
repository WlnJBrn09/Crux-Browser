/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/confirmation_tokens_database_table.h"

#include "base/test/test_future.h"
#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/confirmation_token_info.h"
#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/confirmation_tokens_database_table_test_util.h"
#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/test/confirmation_tokens_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "testing/gmock/include/gmock/gmock.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads::database::table {

class CruxAdsConfirmationTokensDatabaseTableTest : public test::TestBase {
 protected:
  ConfirmationTokens database_table_;
};

TEST_F(CruxAdsConfirmationTokensDatabaseTableTest,
       SaveEmptyConfirmationTokens) {
  // Act
  base::test::TestFuture<bool> save_test_future;
  database_table_.Save({}, save_test_future.GetCallback());
  ASSERT_TRUE(save_test_future.Take());

  // Assert
  base::test::TestFuture<bool, ConfirmationTokenList> get_all_test_future;
  test::GetAll(
      get_all_test_future.GetCallback<bool, const ConfirmationTokenList&>());
  const auto [success, confirmation_tokens] = get_all_test_future.Take();
  EXPECT_TRUE(success);
  EXPECT_THAT(confirmation_tokens, ::testing::IsEmpty());
}

TEST_F(CruxAdsConfirmationTokensDatabaseTableTest, SaveConfirmationTokens) {
  // Act
  base::test::TestFuture<bool> save_test_future;
  database_table_.Save(test::BuildConfirmationTokens(/*count=*/7),
                       save_test_future.GetCallback());
  ASSERT_TRUE(save_test_future.Take());

  // Assert
  base::test::TestFuture<bool, ConfirmationTokenList> get_all_test_future;
  test::GetAll(
      get_all_test_future.GetCallback<bool, const ConfirmationTokenList&>());
  const auto [success, confirmation_tokens] = get_all_test_future.Take();
  EXPECT_TRUE(success);
  EXPECT_EQ(test::BuildConfirmationTokens(/*count=*/7), confirmation_tokens);
}

TEST_F(CruxAdsConfirmationTokensDatabaseTableTest,
       SaveDuplicateConfirmationTokens) {
  // Arrange
  base::test::TestFuture<bool> save_test_future;
  database_table_.Save(test::BuildConfirmationTokens(/*count=*/1),
                       save_test_future.GetCallback());
  ASSERT_TRUE(save_test_future.Take());

  // Act
  base::test::TestFuture<bool> duplicate_test_future;
  database_table_.Save(test::BuildConfirmationTokens(/*count=*/1),
                       duplicate_test_future.GetCallback());
  ASSERT_TRUE(duplicate_test_future.Take());

  // Assert
  base::test::TestFuture<bool, ConfirmationTokenList> get_all_test_future;
  test::GetAll(
      get_all_test_future.GetCallback<bool, const ConfirmationTokenList&>());
  const auto [success, confirmation_tokens] = get_all_test_future.Take();
  EXPECT_TRUE(success);
  EXPECT_EQ(test::BuildConfirmationTokens(/*count=*/1), confirmation_tokens);
}

TEST_F(CruxAdsConfirmationTokensDatabaseTableTest, DeleteConfirmationToken) {
  // Arrange
  base::test::TestFuture<bool> save_test_future;
  database_table_.Save(test::BuildConfirmationTokens(/*count=*/2),
                       save_test_future.GetCallback());
  ASSERT_TRUE(save_test_future.Take());

  // Act
  base::test::TestFuture<bool> delete_test_future;
  database_table_.Delete(test::BuildConfirmationTokens(/*count=*/2).front(),
                         delete_test_future.GetCallback());
  ASSERT_TRUE(delete_test_future.Take());

  // Assert
  base::test::TestFuture<bool, ConfirmationTokenList> get_all_test_future;
  test::GetAll(
      get_all_test_future.GetCallback<bool, const ConfirmationTokenList&>());
  const auto [success, confirmation_tokens] = get_all_test_future.Take();
  EXPECT_TRUE(success);
  EXPECT_EQ((ConfirmationTokenList{
                test::BuildConfirmationTokens(/*count=*/2).back()}),
            confirmation_tokens);
}

TEST_F(CruxAdsConfirmationTokensDatabaseTableTest,
       DoNotDeleteMissingConfirmationToken) {
  // Arrange
  base::test::TestFuture<bool> save_test_future;
  database_table_.Save(test::BuildConfirmationTokens(/*count=*/1),
                       save_test_future.GetCallback());
  ASSERT_TRUE(save_test_future.Take());

  // Act
  base::test::TestFuture<bool> delete_test_future;
  database_table_.Delete(test::BuildConfirmationTokens(/*count=*/2).back(),
                         delete_test_future.GetCallback());
  ASSERT_TRUE(delete_test_future.Take());

  // Assert
  base::test::TestFuture<bool, ConfirmationTokenList> get_all_test_future;
  test::GetAll(
      get_all_test_future.GetCallback<bool, const ConfirmationTokenList&>());
  const auto [success, confirmation_tokens] = get_all_test_future.Take();
  EXPECT_TRUE(success);
  EXPECT_EQ(test::BuildConfirmationTokens(/*count=*/1), confirmation_tokens);
}

TEST_F(CruxAdsConfirmationTokensDatabaseTableTest,
       DeleteAllConfirmationTokens) {
  // Arrange
  base::test::TestFuture<bool> save_test_future;
  database_table_.Save(test::BuildConfirmationTokens(/*count=*/7),
                       save_test_future.GetCallback());
  ASSERT_TRUE(save_test_future.Take());

  // Act
  base::test::TestFuture<bool> delete_all_test_future;
  database_table_.DeleteAll(delete_all_test_future.GetCallback());
  ASSERT_TRUE(delete_all_test_future.Take());

  // Assert
  base::test::TestFuture<bool, ConfirmationTokenList> get_all_test_future;
  test::GetAll(
      get_all_test_future.GetCallback<bool, const ConfirmationTokenList&>());
  const auto [success, confirmation_tokens] = get_all_test_future.Take();
  EXPECT_TRUE(success);
  EXPECT_THAT(confirmation_tokens, ::testing::IsEmpty());
}

}  // namespace crux_ads::database::table
