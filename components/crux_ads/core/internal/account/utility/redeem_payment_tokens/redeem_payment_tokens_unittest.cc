/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/utility/redeem_payment_tokens/redeem_payment_tokens.h"

#include <memory>
#include <string>

#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/payment_token_info.h"
#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/payment_token_util.h"
#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/payment_tokens.h"
#include "crux/components/crux_ads/core/internal/account/tokens/payment_tokens/test/payment_tokens_test_util.h"
#include "crux/components/crux_ads/core/internal/account/utility/redeem_payment_tokens/test/redeem_payment_tokens_delegate_mock.h"
#include "crux/components/crux_ads/core/internal/account/utility/redeem_payment_tokens/test/redeem_payment_tokens_test_util.h"
#include "crux/components/crux_ads/core/internal/account/utility/redeem_payment_tokens/url_request_builders/redeem_payment_tokens_url_request_builder_util.h"
#include "crux/components/crux_ads/core/internal/account/wallet/test/wallet_test_constants.h"
#include "crux/components/crux_ads/core/internal/account/wallet/test/wallet_test_util.h"
#include "crux/components/crux_ads/core/internal/account/wallet/wallet_info.h"
#include "crux/components/crux_ads/core/internal/common/test/mock_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/profile_pref_value_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#include "net/http/http_status_code.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsRedeemPaymentTokensTest : public test::TestBase {
 protected:
  CruxAdsRedeemPaymentTokensTest()
      : redeem_payment_tokens_(std::make_unique<RedeemPaymentTokens>()) {
    redeem_payment_tokens_->SetDelegate(&delegate_mock_);
  }

  std::unique_ptr<RedeemPaymentTokens> redeem_payment_tokens_;
  RedeemPaymentTokensDelegateMock delegate_mock_;
};

TEST_F(CruxAdsRedeemPaymentTokensTest, RedeemPaymentTokens) {
  // Arrange
  const test::URLResponseMap url_responses = {
      {BuildRedeemPaymentTokensUrlPath(test::kWalletPaymentId),
       {{net::HTTP_OK, test::BuildRedeemPaymentTokensUrlResponseBody()}}}};
  test::MockUrlResponses(ads_client_mock_, url_responses);

  test::SetProfileTimePrefValue(prefs::kNextPaymentTokenRedemptionAt,
                                test::Now());

  test::SetPaymentTokens(/*count=*/1);

  // Act & Assert
  EXPECT_CALL(delegate_mock_, OnDidRedeemPaymentTokens);

  EXPECT_CALL(delegate_mock_, OnFailedToRedeemPaymentTokens).Times(0);

  EXPECT_CALL(delegate_mock_, OnDidScheduleNextPaymentTokenRedemption);

  EXPECT_CALL(delegate_mock_, OnWillRetryRedeemingPaymentTokens).Times(0);

  EXPECT_CALL(delegate_mock_, OnDidRetryRedeemingPaymentTokens).Times(0);

  const WalletInfo wallet = test::Wallet();
  redeem_payment_tokens_->MaybeRedeemAfterDelay(wallet);
  FastForwardClockToNextPendingTask();

  EXPECT_TRUE(PaymentTokensIsEmpty());
}

TEST_F(CruxAdsRedeemPaymentTokensTest, RedeemPaymentTokensMultipleTimes) {
  // Arrange
  const test::URLResponseMap url_responses = {
      {BuildRedeemPaymentTokensUrlPath(test::kWalletPaymentId),
       {{net::HTTP_OK, test::BuildRedeemPaymentTokensUrlResponseBody()},
        {net::HTTP_OK, test::BuildRedeemPaymentTokensUrlResponseBody()}}}};
  test::MockUrlResponses(ads_client_mock_, url_responses);

  test::SetProfileTimePrefValue(prefs::kNextPaymentTokenRedemptionAt,
                                test::Now());

  const PaymentTokenList payment_tokens = test::SetPaymentTokens(/*count=*/1);

  EXPECT_CALL(delegate_mock_, OnDidRedeemPaymentTokens);
  EXPECT_CALL(delegate_mock_, OnFailedToRedeemPaymentTokens).Times(0);
  EXPECT_CALL(delegate_mock_, OnDidScheduleNextPaymentTokenRedemption);
  EXPECT_CALL(delegate_mock_, OnWillRetryRedeemingPaymentTokens).Times(0);
  EXPECT_CALL(delegate_mock_, OnDidRetryRedeemingPaymentTokens).Times(0);
  const WalletInfo wallet = test::Wallet();
  redeem_payment_tokens_->MaybeRedeemAfterDelay(wallet);
  FastForwardClockToNextPendingTask();

  test::GetPaymentTokens().SetTokens(payment_tokens);

  // Act & Assert
  EXPECT_CALL(delegate_mock_, OnDidRedeemPaymentTokens);
  EXPECT_CALL(delegate_mock_, OnDidScheduleNextPaymentTokenRedemption);
  FastForwardClockToNextPendingTask();

  EXPECT_EQ(1U, GetPendingTaskCount());
}

TEST_F(CruxAdsRedeemPaymentTokensTest, ScheduleNextTokenRedemption) {
  // Arrange
  const test::URLResponseMap url_responses = {
      {BuildRedeemPaymentTokensUrlPath(test::kWalletPaymentId),
       {{net::HTTP_OK, test::BuildRedeemPaymentTokensUrlResponseBody()}}}};
  test::MockUrlResponses(ads_client_mock_, url_responses);

  test::SetProfileTimePrefValue(prefs::kNextPaymentTokenRedemptionAt,
                                test::Now());

  test::SetPaymentTokens(/*count=*/1);

  // Act & Assert
  EXPECT_CALL(delegate_mock_, OnDidRedeemPaymentTokens);
  EXPECT_CALL(delegate_mock_, OnFailedToRedeemPaymentTokens).Times(0);
  EXPECT_CALL(delegate_mock_, OnDidScheduleNextPaymentTokenRedemption);
  EXPECT_CALL(delegate_mock_, OnWillRetryRedeemingPaymentTokens).Times(0);
  EXPECT_CALL(delegate_mock_, OnDidRetryRedeemingPaymentTokens).Times(0);
  const WalletInfo wallet = test::Wallet();
  redeem_payment_tokens_->MaybeRedeemAfterDelay(wallet);
  FastForwardClockToNextPendingTask();

  EXPECT_TRUE(PaymentTokensIsEmpty());
}

TEST_F(CruxAdsRedeemPaymentTokensTest, NoPaymentTokens) {
  // Arrange
  test::SetProfileTimePrefValue(prefs::kNextPaymentTokenRedemptionAt,
                                test::Now());

  // Act & Assert
  EXPECT_CALL(ads_client_mock_, UrlRequest).Times(0);
  EXPECT_CALL(delegate_mock_, OnDidRedeemPaymentTokens).Times(0);
  EXPECT_CALL(delegate_mock_, OnFailedToRedeemPaymentTokens).Times(0);
  EXPECT_CALL(delegate_mock_, OnDidScheduleNextPaymentTokenRedemption);
  EXPECT_CALL(delegate_mock_, OnWillRetryRedeemingPaymentTokens).Times(0);
  EXPECT_CALL(delegate_mock_, OnDidRetryRedeemingPaymentTokens).Times(0);
  const WalletInfo wallet = test::Wallet();
  redeem_payment_tokens_->MaybeRedeemAfterDelay(wallet);
  FastForwardClockToNextPendingTask();

  EXPECT_TRUE(PaymentTokensIsEmpty());
}

TEST_F(CruxAdsRedeemPaymentTokensTest, Retry) {
  // Arrange
  const test::URLResponseMap url_responses = {
      {BuildRedeemPaymentTokensUrlPath(test::kWalletPaymentId),
       {{net::HTTP_INTERNAL_SERVER_ERROR,
         /*response_body=*/std::string(
             net::GetHttpReasonPhrase(net::HTTP_NOT_FOUND))},
        {net::HTTP_OK, test::BuildRedeemPaymentTokensUrlResponseBody()}}}};
  test::MockUrlResponses(ads_client_mock_, url_responses);

  test::SetProfileTimePrefValue(prefs::kNextPaymentTokenRedemptionAt,
                                test::Now());

  test::SetPaymentTokens(/*count=*/1);

  // Act & Assert
  const ::testing::InSequence s;
  EXPECT_CALL(delegate_mock_, OnFailedToRedeemPaymentTokens);
  EXPECT_CALL(delegate_mock_, OnWillRetryRedeemingPaymentTokens);
  EXPECT_CALL(delegate_mock_, OnDidRetryRedeemingPaymentTokens);
  EXPECT_CALL(delegate_mock_, OnDidRedeemPaymentTokens);
  EXPECT_CALL(delegate_mock_, OnDidScheduleNextPaymentTokenRedemption);
  const WalletInfo wallet = test::Wallet();
  redeem_payment_tokens_->MaybeRedeemAfterDelay(wallet);
  FastForwardClockToNextPendingTask();
  FastForwardClockToNextPendingTask();

  EXPECT_TRUE(PaymentTokensIsEmpty());
}

}  // namespace crux_ads
