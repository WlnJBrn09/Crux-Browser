/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/crux_origin_startup/crux_origin_startup_handler.h"

#include <memory>
#include <string>
#include <utility>

#include "base/functional/bind.h"
#include "base/test/test_future.h"
#include "crux/components/crux_origin/pref_names.h"
#include "crux/components/skus/browser/test/fake_skus_service.h"
#include "build/build_config.h"
#include "components/grit/crux_components_strings.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/testing_pref_service.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "ui/base/l10n/l10n_util.h"

class CruxOriginStartupHandlerTest : public testing::Test {
 public:
  void SetUp() override {
    local_state_.registry()->RegisterBooleanPref(
        crux_origin::kOriginPurchaseValidated, false);
#if BUILDFLAG(IS_LINUX)
    local_state_.registry()->RegisterBooleanPref(
        crux_origin::kOriginFreeTierAccepted, false);
#endif
  }

  std::unique_ptr<CruxOriginStartupHandler> CreateHandler(
      CruxOriginStartupHandler::SkusServiceGetter skus_getter =
          CruxOriginStartupHandler::SkusServiceGetter(),
      base::RepeatingClosure open_buy_window_callback =
          base::RepeatingClosure(),
      base::OnceClosure close_dialog_callback = base::OnceClosure()) {
    return std::make_unique<CruxOriginStartupHandler>(
        std::move(skus_getter), &local_state_,
        std::move(open_buy_window_callback), std::move(close_dialog_callback));
  }

  std::unique_ptr<CruxOriginStartupHandler> CreateHandlerWithSkus() {
    return CreateHandler(base::BindRepeating(
        &CruxOriginStartupHandlerTest::GetSkusServiceRemote,
        base::Unretained(this)));
  }

  mojo::PendingRemote<skus::mojom::SkusService> GetSkusServiceRemote() {
    return fake_skus_service_.MakeRemote();
  }

 protected:
  content::BrowserTaskEnvironment task_environment_;
  TestingPrefServiceSimple local_state_;
  skus::FakeSkusService fake_skus_service_;
};

TEST_F(CruxOriginStartupHandlerTest, OpenBuyWindowCallsCallback) {
  bool buy_window_opened = false;
  auto handler =
      CreateHandler(CruxOriginStartupHandler::SkusServiceGetter(),
                    base::BindRepeating([](bool* opened) { *opened = true; },
                                        &buy_window_opened));

  handler->OpenBuyWindow();
  EXPECT_TRUE(buy_window_opened);
}

TEST_F(CruxOriginStartupHandlerTest, CloseDialogBlockedWithoutValidatedPref) {
  bool dialog_closed = false;
  auto handler = CreateHandler(
      CruxOriginStartupHandler::SkusServiceGetter(), base::RepeatingClosure(),
      base::BindOnce([](bool* closed) { *closed = true; }, &dialog_closed));

  // CloseDialog should not fire the callback unless the pref is set.
  handler->CloseDialog();
  EXPECT_FALSE(dialog_closed);
}

TEST_F(CruxOriginStartupHandlerTest, CloseDialogAllowedWithValidatedPref) {
  bool dialog_closed = false;
  auto handler = CreateHandler(
      CruxOriginStartupHandler::SkusServiceGetter(), base::RepeatingClosure(),
      base::BindOnce([](bool* closed) { *closed = true; }, &dialog_closed));

  // Once the pref is set (by credential verification), CloseDialog works.
  local_state_.SetBoolean(crux_origin::kOriginPurchaseValidated, true);
  handler->CloseDialog();
  EXPECT_TRUE(dialog_closed);
}

TEST_F(CruxOriginStartupHandlerTest,
       CheckPurchaseStateReturnsFalseWhenSkusUnavailable) {
  // Without a SkusServiceGetter, the handler can't connect
  // to the SKU service, so CheckPurchaseState should return false.
  auto handler = CreateHandler();

  base::test::TestFuture<bool> future;
  handler->CheckPurchaseState(future.GetCallback());

  EXPECT_FALSE(future.Get());
}

TEST_F(CruxOriginStartupHandlerTest,
       VerifyPurchaseIdReturnsFalseWhenSkusUnavailable) {
  auto handler = CreateHandler();

  base::test::TestFuture<bool, const std::string&> future;
  handler->VerifyPurchaseId("test-purchase-id", future.GetCallback());

  auto [success, error] = future.Get();
  EXPECT_FALSE(success);
  EXPECT_EQ(error, l10n_util::GetStringUTF8(
                       IDS_CRUX_ORIGIN_STARTUP_ERROR_SKUS_CONNECTION));
}

TEST_F(CruxOriginStartupHandlerTest, PrefDefaultIsFalse) {
  EXPECT_FALSE(local_state_.GetBoolean(crux_origin::kOriginPurchaseValidated));
}

TEST_F(CruxOriginStartupHandlerTest,
       CheckPurchaseStateReturnsTrueWithRemainingCredentials) {
  fake_skus_service_.SetCredentialSummaryResponse(
      R"({"remaining_credential_count": 1})");

  auto handler = CreateHandlerWithSkus();

  base::test::TestFuture<bool> future;
  handler->CheckPurchaseState(future.GetCallback());

  EXPECT_TRUE(future.Get());
  EXPECT_TRUE(local_state_.GetBoolean(crux_origin::kOriginPurchaseValidated));
}

TEST_F(CruxOriginStartupHandlerTest,
       CheckPurchaseStateReturnsTrueWithExpiresAt) {
  fake_skus_service_.SetCredentialSummaryResponse(
      R"({"remaining_credential_count": 0, "expires_at": "2027-01-01"})");

  auto handler = CreateHandlerWithSkus();

  base::test::TestFuture<bool> future;
  handler->CheckPurchaseState(future.GetCallback());

  EXPECT_TRUE(future.Get());
  EXPECT_TRUE(local_state_.GetBoolean(crux_origin::kOriginPurchaseValidated));
}

TEST_F(CruxOriginStartupHandlerTest,
       CheckPurchaseStateReturnsFalseWithNoCredentials) {
  fake_skus_service_.SetCredentialSummaryResponse(
      R"({"remaining_credential_count": 0})");

  auto handler = CreateHandlerWithSkus();

  base::test::TestFuture<bool> future;
  handler->CheckPurchaseState(future.GetCallback());

  EXPECT_FALSE(future.Get());
  EXPECT_FALSE(local_state_.GetBoolean(crux_origin::kOriginPurchaseValidated));
}

TEST_F(CruxOriginStartupHandlerTest,
       CheckPurchaseStateReturnsFalseWithEmptyResponse) {
  fake_skus_service_.SetCredentialSummaryResponse("");

  auto handler = CreateHandlerWithSkus();

  base::test::TestFuture<bool> future;
  handler->CheckPurchaseState(future.GetCallback());

  EXPECT_FALSE(future.Get());
}

TEST_F(CruxOriginStartupHandlerTest,
       VerifyPurchaseIdSucceedsWithValidCredentials) {
  fake_skus_service_.SetCredentialSummaryResponse(
      R"({"remaining_credential_count": 1})");

  auto handler = CreateHandlerWithSkus();

  base::test::TestFuture<bool, const std::string&> future;
  handler->VerifyPurchaseId("valid-order-id", future.GetCallback());

  auto [success, error] = future.Get();
  EXPECT_TRUE(success);
  EXPECT_TRUE(error.empty());
  EXPECT_TRUE(local_state_.GetBoolean(crux_origin::kOriginPurchaseValidated));
}

TEST_F(CruxOriginStartupHandlerTest, VerifyPurchaseIdFailsWithNoCredentials) {
  fake_skus_service_.SetCredentialSummaryResponse(
      R"({"remaining_credential_count": 0})");

  auto handler = CreateHandlerWithSkus();

  base::test::TestFuture<bool, const std::string&> future;
  handler->VerifyPurchaseId("some-order-id", future.GetCallback());

  auto [success, error] = future.Get();
  EXPECT_FALSE(success);
  EXPECT_EQ(error, l10n_util::GetStringUTF8(
                       IDS_CRUX_ORIGIN_STARTUP_ERROR_PURCHASE_NOT_FOUND));
  EXPECT_FALSE(local_state_.GetBoolean(crux_origin::kOriginPurchaseValidated));
}

TEST_F(CruxOriginStartupHandlerTest,
       VerifyPurchaseIdFailsWithEmptyPurchaseId) {
  auto handler = CreateHandlerWithSkus();

  base::test::TestFuture<bool, const std::string&> future;
  handler->VerifyPurchaseId("", future.GetCallback());

  auto [success, error] = future.Get();
  EXPECT_FALSE(success);
  EXPECT_EQ(error, l10n_util::GetStringUTF8(
                       IDS_CRUX_ORIGIN_STARTUP_ERROR_EMPTY_PURCHASE_ID));
}

TEST_F(CruxOriginStartupHandlerTest,
       VerifyPurchaseIdFailsWithWhitespaceOnlyPurchaseId) {
  auto handler = CreateHandlerWithSkus();

  base::test::TestFuture<bool, const std::string&> future;
  handler->VerifyPurchaseId("   ", future.GetCallback());

  auto [success, error] = future.Get();
  EXPECT_FALSE(success);
  EXPECT_EQ(error, l10n_util::GetStringUTF8(
                       IDS_CRUX_ORIGIN_STARTUP_ERROR_EMPTY_PURCHASE_ID));
}

#if BUILDFLAG(IS_LINUX)
TEST_F(CruxOriginStartupHandlerTest,
       ProceedFreeClosesWithoutPurchaseValidation) {
  bool dialog_closed = false;
  auto handler = CreateHandler(
      CruxOriginStartupHandler::SkusServiceGetter(), base::RepeatingClosure(),
      base::BindOnce([](bool* closed) { *closed = true; }, &dialog_closed));

  // ProceedFree should close the dialog without requiring purchase
  // validation, unlike CloseDialog which requires the pref to be set.
  EXPECT_FALSE(local_state_.GetBoolean(crux_origin::kOriginPurchaseValidated));
  EXPECT_FALSE(local_state_.GetBoolean(crux_origin::kOriginFreeTierAccepted));
  handler->ProceedFree();
  EXPECT_TRUE(dialog_closed);
  // Should mark free tier as accepted but not purchase as validated.
  EXPECT_TRUE(local_state_.GetBoolean(crux_origin::kOriginFreeTierAccepted));
  EXPECT_FALSE(local_state_.GetBoolean(crux_origin::kOriginPurchaseValidated));
}
#endif
