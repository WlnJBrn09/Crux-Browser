// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/settings/crux_clear_browsing_data_handler.h"

#include <memory>
#include <string>
#include <utility>

#include "base/test/bind.h"
#include "base/test/gmock_callback_support.h"
#include "base/values.h"
#include "crux/browser/crux_ads/ads_service_factory.h"
#include "crux/components/crux_ads/core/browser/service/test/ads_service_mock.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "chrome/test/base/testing_profile.h"
#include "components/keyed_service/core/keyed_service.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/web_contents.h"
#include "content/public/test/browser_task_environment.h"
#include "content/public/test/test_web_ui.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace settings {

class TestingCruxClearBrowsingDataHandler
    : public CruxClearBrowsingDataHandler {
 public:
  explicit TestingCruxClearBrowsingDataHandler(Profile* profile)
      : CruxClearBrowsingDataHandler(&test_web_ui_, profile) {
    web_contents_ = content::WebContents::Create(
        content::WebContents::CreateParams(profile));
    test_web_ui_.set_web_contents(web_contents_.get());
    set_web_ui(&test_web_ui_);
  }

  ~TestingCruxClearBrowsingDataHandler() override { set_web_ui(nullptr); }

  content::TestWebUI* test_web_ui() { return &test_web_ui_; }

  size_t javascript_allowed_count() const { return javascript_allowed_count_; }

  void HandleGetCruxRewardsEnabled(const base::ListValue& args) {
    CruxClearBrowsingDataHandler::HandleGetCruxRewardsEnabled(args);
  }

  void HandleClearCruxAdsData(const base::ListValue& args) {
    CruxClearBrowsingDataHandler::HandleClearCruxAdsData(args);
  }

 private:
  // The base `ClearBrowsingDataHandler::RegisterMessages` registers handlers
  // via `WebUI`, which requires services not available in unit tests.
  void RegisterMessages() override {}

  // The base `ClearBrowsingDataHandler::OnJavascriptAllowed` observes
  // `TemplateURLService` and adds browsing data counters, and
  // `OnJavascriptDisallowed` tears them down, both of which require services
  // not available in unit tests.
  void OnJavascriptAllowed() override { ++javascript_allowed_count_; }
  void OnJavascriptDisallowed() override { --javascript_allowed_count_; }

  std::unique_ptr<content::WebContents> web_contents_;
  content::TestWebUI test_web_ui_;

  // Tracks allow/disallow calls. Expected to be 0 (disallowed) or 1 (allowed);
  // a value greater than 1 indicates a developer called `AllowJavascript`
  // more than once without a corresponding `DisallowJavascript`.
  size_t javascript_allowed_count_ = 0;
};

void VerifyAdsDataClearedResponseExpectation(content::TestWebUI& test_web_ui,
                                             const std::string& callback_id,
                                             bool expected_success) {
  const content::TestWebUI::CallData& call_data =
      *test_web_ui.call_data().back();
  EXPECT_EQ("cr.webUIResponse", call_data.function_name());
  EXPECT_EQ(callback_id, call_data.arg1()->GetString());
  EXPECT_TRUE(/*resolved*/ call_data.arg2()->GetBool());
  EXPECT_EQ(expected_success, /*success*/ call_data.arg3()->GetBool());
}

class CruxClearBrowsingDataHandlerTest : public testing::Test {
 protected:
  crux_ads::AdsServiceMock* SetUpAdsServiceMock() {
    crux_ads::AdsServiceFactory::GetInstance()->SetTestingFactory(
        profile_.get(),
        base::BindLambdaForTesting([](content::BrowserContext* /*context*/)
                                       -> std::unique_ptr<KeyedService> {
          return std::make_unique<crux_ads::AdsServiceMock>();
        }));

    return static_cast<crux_ads::AdsServiceMock*>(
        crux_ads::AdsServiceFactory::GetForProfile(profile_.get()));
  }

  content::BrowserTaskEnvironment browser_task_environment_;

  std::unique_ptr<TestingProfile> profile_ = TestingProfile::Builder().Build();
};

TEST_F(CruxClearBrowsingDataHandlerTest,
       HandleGetCruxRewardsEnabledResolvesWithFalseWhenDisabled) {
  // Arrange
  profile_->GetPrefs()->SetBoolean(crux_rewards::prefs::kEnabled, false);

  TestingCruxClearBrowsingDataHandler handler(profile_.get());

  // Act
  handler.HandleGetCruxRewardsEnabled(
      /*args=*/base::ListValue().Append(/*callback_id=*/"foo"));

  // Assert
  EXPECT_EQ(1U, handler.javascript_allowed_count());
  const content::TestWebUI::CallData& call_data =
      *handler.test_web_ui()->call_data().back();
  EXPECT_EQ("cr.webUIResponse", call_data.function_name());
  EXPECT_EQ(/*callback_id=*/"foo", call_data.arg1()->GetString());
  EXPECT_TRUE(/*resolved*/ call_data.arg2()->GetBool());
  EXPECT_FALSE(/*rewards_enabled*/ call_data.arg3()->GetBool());
}

TEST_F(CruxClearBrowsingDataHandlerTest,
       HandleGetCruxRewardsEnabledResolvesWithTrueWhenEnabled) {
  // Arrange
  profile_->GetPrefs()->SetBoolean(crux_rewards::prefs::kEnabled, true);

  TestingCruxClearBrowsingDataHandler handler(profile_.get());

  // Act
  handler.HandleGetCruxRewardsEnabled(
      /*args=*/base::ListValue().Append(/*callback_id=*/"foo"));

  // Assert
  EXPECT_EQ(1U, handler.javascript_allowed_count());
  const content::TestWebUI::CallData& call_data =
      *handler.test_web_ui()->call_data().back();
  EXPECT_EQ("cr.webUIResponse", call_data.function_name());
  EXPECT_EQ(/*callback_id=*/"foo", call_data.arg1()->GetString());
  EXPECT_TRUE(/*resolved*/ call_data.arg2()->GetBool());
  EXPECT_TRUE(/*rewards_enabled*/ call_data.arg3()->GetBool());
}

TEST_F(CruxClearBrowsingDataHandlerTest,
       HandleClearCruxAdsDataResolvesWithFailureWhenServiceIsNull) {
  // Arrange
  TestingCruxClearBrowsingDataHandler handler(profile_.get());

  // Act
  handler.HandleClearCruxAdsData(
      /*args=*/base::ListValue().Append(/*callback_id=*/"foo"));

  // Assert
  EXPECT_EQ(1U, handler.javascript_allowed_count());
  VerifyAdsDataClearedResponseExpectation(*handler.test_web_ui(),
                                          /*callback_id=*/"foo",
                                          /*expected_success=*/false);
}

TEST_F(CruxClearBrowsingDataHandlerTest,
       HandleClearCruxAdsDataResolvesWithSuccessWhenClearingSucceeds) {
  // Arrange
  crux_ads::AdsServiceMock* const ads_service_mock = SetUpAdsServiceMock();

  TestingCruxClearBrowsingDataHandler handler(profile_.get());

  EXPECT_CALL(*ads_service_mock, ClearData)
      .WillOnce(base::test::RunOnceCallback<0>(/*success=*/true));

  // Act
  handler.HandleClearCruxAdsData(
      /*args=*/base::ListValue().Append(/*callback_id=*/"foo"));

  // Assert
  EXPECT_EQ(1U, handler.javascript_allowed_count());
  VerifyAdsDataClearedResponseExpectation(*handler.test_web_ui(),
                                          /*callback_id=*/"foo",
                                          /*expected_success=*/true);
}

TEST_F(CruxClearBrowsingDataHandlerTest,
       HandleClearCruxAdsDataResolvesWithFailureWhenClearingFails) {
  // Arrange
  crux_ads::AdsServiceMock* const ads_service_mock = SetUpAdsServiceMock();

  TestingCruxClearBrowsingDataHandler handler(profile_.get());

  EXPECT_CALL(*ads_service_mock, ClearData)
      .WillOnce(base::test::RunOnceCallback<0>(/*success=*/false));

  // Act
  handler.HandleClearCruxAdsData(
      /*args=*/base::ListValue().Append(/*callback_id=*/"foo"));

  // Assert
  EXPECT_EQ(1U, handler.javascript_allowed_count());
  VerifyAdsDataClearedResponseExpectation(*handler.test_web_ui(),
                                          /*callback_id=*/"foo",
                                          /*expected_success=*/false);
}

TEST_F(
    CruxClearBrowsingDataHandlerTest,
    HandleClearCruxAdsDataDoesNotCrashWhenHandlerDestroyedBeforeClearingCompletes) {
  // Arrange
  crux_ads::AdsServiceMock* const ads_service_mock = SetUpAdsServiceMock();

  crux_ads::ResultCallback captured_callback;
  EXPECT_CALL(*ads_service_mock, ClearData)
      .WillOnce([&captured_callback](crux_ads::ResultCallback callback) {
        captured_callback = std::move(callback);
      });

  auto handler =
      std::make_unique<TestingCruxClearBrowsingDataHandler>(profile_.get());
  handler->HandleClearCruxAdsData(
      /*args=*/base::ListValue().Append(/*callback_id=*/"foo"));
  ASSERT_TRUE(captured_callback);

  // Act
  handler.reset();

  // Assert
  std::move(captured_callback).Run(/*success=*/true);
}

TEST_F(CruxClearBrowsingDataHandlerTest,
       HandleClearCruxAdsDataDoesNotResolveAfterJavascriptDisallowed) {
  // Arrange
  crux_ads::AdsServiceMock* const ads_service_mock = SetUpAdsServiceMock();

  crux_ads::ResultCallback captured_callback;
  EXPECT_CALL(*ads_service_mock, ClearData)
      .WillOnce([&captured_callback](crux_ads::ResultCallback callback) {
        captured_callback = std::move(callback);
      });

  TestingCruxClearBrowsingDataHandler handler(profile_.get());
  handler.HandleClearCruxAdsData(
      /*args=*/base::ListValue().Append(/*callback_id=*/"foo"));
  ASSERT_TRUE(captured_callback);

  handler.DisallowJavascript();

  // Act
  std::move(captured_callback).Run(/*success=*/true);

  // Assert
  EXPECT_TRUE(handler.test_web_ui()->call_data().empty());
}

TEST_F(CruxClearBrowsingDataHandlerTest,
       RewardsEnabledPrefChangeFiresListenerWhenJavascriptAllowed) {
  // Arrange
  profile_->GetPrefs()->SetBoolean(crux_rewards::prefs::kEnabled, false);

  TestingCruxClearBrowsingDataHandler handler(profile_.get());
  handler.AllowJavascriptForTesting();

  // Act
  profile_->GetPrefs()->SetBoolean(crux_rewards::prefs::kEnabled, true);

  // Assert
  EXPECT_EQ(1U, handler.javascript_allowed_count());
  const content::TestWebUI::CallData& call_data =
      *handler.test_web_ui()->call_data().back();
  EXPECT_EQ("cr.webUIListenerCallback", call_data.function_name());
  EXPECT_EQ("crux-rewards-enabled-changed",
            /*event_name*/ call_data.arg1()->GetString());
  EXPECT_TRUE(/*rewards_enabled*/ call_data.arg2()->GetBool());
}

TEST_F(CruxClearBrowsingDataHandlerTest,
       RewardsEnabledPrefChangeDoesNotFireListenerAfterJavascriptDisallowed) {
  // Arrange
  profile_->GetPrefs()->SetBoolean(crux_rewards::prefs::kEnabled, false);

  TestingCruxClearBrowsingDataHandler handler(profile_.get());
  handler.AllowJavascriptForTesting();
  handler.DisallowJavascript();

  // Act
  profile_->GetPrefs()->SetBoolean(crux_rewards::prefs::kEnabled, true);

  // Assert
  EXPECT_EQ(0U, handler.javascript_allowed_count());
  EXPECT_TRUE(handler.test_web_ui()->call_data().empty());
}

TEST_F(CruxClearBrowsingDataHandlerTest,
       RewardsEnabledPrefChangeDoesNotFireListenerWhenJavascriptNotAllowed) {
  // Arrange
  profile_->GetPrefs()->SetBoolean(crux_rewards::prefs::kEnabled, false);

  TestingCruxClearBrowsingDataHandler handler(profile_.get());

  // Act
  profile_->GetPrefs()->SetBoolean(crux_rewards::prefs::kEnabled, true);

  // Assert
  EXPECT_EQ(0U, handler.javascript_allowed_count());
  EXPECT_TRUE(handler.test_web_ui()->call_data().empty());
}

}  // namespace settings
