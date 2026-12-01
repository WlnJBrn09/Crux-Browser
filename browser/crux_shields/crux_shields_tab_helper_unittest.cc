// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/crux_shields/crux_shields_tab_helper.h"

#include <memory>

#include "base/test/scoped_feature_list.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_shields/core/common/pref_names.h"
#include "chrome/test/base/chrome_render_view_host_test_harness.h"
#include "chrome/test/base/testing_browser_process.h"
#include "chrome/test/base/testing_profile.h"
#include "components/favicon/content/content_favicon_driver.h"
#include "components/favicon/core/test/mock_favicon_service.h"
#include "components/prefs/testing_pref_service.h"
#include "components/tabs/public/mock_tab_interface.h"
#include "content/public/browser/navigation_entry.h"
#include "content/public/test/navigation_simulator.h"
#include "content/public/test/test_renderer_host.h"
#include "content/public/test/web_contents_tester.h"
#include "content/test/test_web_contents.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_shields {

namespace {

class MockCruxShieldsTabHelperObserver
    : public CruxShieldsTabHelper::Observer {
 public:
  MOCK_METHOD(void, OnResourcesChanged, (), (override));
  MOCK_METHOD(void, OnFaviconUpdated, (), (override));
  MOCK_METHOD(void, OnShieldsEnabledChanged, (), (override));
  MOCK_METHOD(void, OnShieldsAdBlockOnlyModeEnabledChanged, (), (override));
  MOCK_METHOD(void, OnRepeatedReloadsDetected, (), (override));
};

}  // namespace

class CruxShieldsTabHelperUnitTest
    : public content::RenderViewHostTestHarness {
 public:
  CruxShieldsTabHelperUnitTest()
      : content::RenderViewHostTestHarness(
            base::test::TaskEnvironment::TimeSource::MOCK_TIME) {}

  ~CruxShieldsTabHelperUnitTest() override = default;

  void SetUp() override {
    content::RenderViewHostTestHarness::SetUp();

    favicon::ContentFaviconDriver::CreateForWebContents(web_contents(),
                                                        &favicon_service_);
    ON_CALL(tab_, GetContents()).WillByDefault(testing::Return(web_contents()));
    crux_shields_tab_helper_ = std::make_unique<CruxShieldsTabHelper>(tab_);
    observer_ = std::make_unique<
        testing::NiceMock<MockCruxShieldsTabHelperObserver>>();
    crux_shields_tab_helper_->AddObserver(observer_.get());

    TestingBrowserProcess::GetGlobal()->SetApplicationLocale("en-US");
  }

  void TearDown() override {
    crux_shields_tab_helper_->RemoveObserver(observer_.get());
    crux_shields_tab_helper_.reset();
    content::RenderViewHostTestHarness::TearDown();
  }

  std::unique_ptr<content::BrowserContext> CreateBrowserContext() override {
    return std::make_unique<TestingProfile>();
  }

  void NavigateTo(GURL url) {
    content::NavigationSimulator::NavigateAndCommitFromBrowser(web_contents(),
                                                               url);
    EXPECT_EQ(web_contents()->GetLastCommittedURL(), url);
  }

  void Reload() { content::NavigationSimulator::Reload(web_contents()); }

  PrefService* profile_prefs() {
    return Profile::FromBrowserContext(web_contents()->GetBrowserContext())
        ->GetPrefs();
  }

  void SetApplicationLocale(const std::string& locale) {
    TestingBrowserProcess::GetGlobal()->SetApplicationLocale(locale);
  }

  PrefService* local_state() {
    return TestingBrowserProcess::GetGlobal()->GetTestingLocalState();
  }

 protected:
  testing::NiceMock<favicon::MockFaviconService> favicon_service_;
  std::unique_ptr<testing::NiceMock<MockCruxShieldsTabHelperObserver>>
      observer_;
  tabs::MockTabInterface tab_;
  std::unique_ptr<CruxShieldsTabHelper> crux_shields_tab_helper_;
  base::test::ScopedFeatureList feature_list_;
};

TEST_F(CruxShieldsTabHelperUnitTest,
       DontTriggerOnRepeatedReloadsDetectedWhenFeatureDisabled) {
  feature_list_.InitAndDisableFeature(features::kAdblockOnlyMode);

  EXPECT_CALL(*observer_, OnRepeatedReloadsDetected).Times(0);

  NavigateTo(GURL("https://example.com"));
  Reload();
  Reload();
  Reload();
}

TEST_F(CruxShieldsTabHelperUnitTest,
       DontTriggerOnRepeatedReloadsDetectedWhenLocaleNotSupported) {
  SetApplicationLocale("fr-FR");

  EXPECT_CALL(*observer_, OnRepeatedReloadsDetected).Times(0);

  NavigateTo(GURL("https://example.com"));
  Reload();
  Reload();
  Reload();
}

TEST_F(CruxShieldsTabHelperUnitTest,
       DontTriggerOnRepeatedReloadsDetectedWhenAdBlockOnlyModeAlreadyEnabled) {
  feature_list_.InitAndEnableFeatureWithParameters(
      features::kAdblockOnlyMode,
      {
          {features::kAdblockOnlyModePromptAfterPageReloadsMin.name, "1"},
          {features::kAdblockOnlyModePromptAfterPageReloadsMax.name, "2"},
          {features::kAdblockOnlyModePromptAfterPageReloadsInterval.name, "1s"},
      });
  local_state()->SetBoolean(crux_shields::prefs::kAdBlockOnlyModeEnabled,
                            true);

  EXPECT_CALL(*observer_, OnRepeatedReloadsDetected).Times(0);

  NavigateTo(GURL("https://example.com"));
  Reload();
  Reload();
  Reload();
}

TEST_F(CruxShieldsTabHelperUnitTest,
       DontTriggerOnRepeatedReloadsDetectedOnNotReloadNavigation) {
  feature_list_.InitAndEnableFeatureWithParameters(
      features::kAdblockOnlyMode,
      {
          {features::kAdblockOnlyModePromptAfterPageReloadsMin.name, "1"},
          {features::kAdblockOnlyModePromptAfterPageReloadsMax.name, "2"},
          {features::kAdblockOnlyModePromptAfterPageReloadsInterval.name, "1s"},
      });

  EXPECT_CALL(*observer_, OnRepeatedReloadsDetected).Times(0);

  NavigateTo(GURL("https://example.com"));
  NavigateTo(GURL("https://example.com"));
  NavigateTo(GURL("https://example.com"));
  NavigateTo(GURL("https://example.com"));
  NavigateTo(GURL("https://example.com"));
}

TEST_F(CruxShieldsTabHelperUnitTest,
       DontTriggerOnRepeatedReloadsDetectedWhenReloadsByShieldsChanges) {
  feature_list_.InitAndEnableFeatureWithParameters(
      features::kAdblockOnlyMode,
      {
          {features::kAdblockOnlyModePromptAfterPageReloadsMin.name, "1"},
          {features::kAdblockOnlyModePromptAfterPageReloadsMax.name, "2"},
          {features::kAdblockOnlyModePromptAfterPageReloadsInterval.name, "1s"},
      });

  EXPECT_CALL(*observer_, OnRepeatedReloadsDetected).Times(0);

  crux_shields_tab_helper_->SetCruxShieldsEnabled(true);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(true);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
}

TEST_F(CruxShieldsTabHelperUnitTest,
       DontTriggerOnRepeatedReloadsDetectedByZeroCountFeatureParameters) {
  feature_list_.InitAndEnableFeatureWithParameters(
      features::kAdblockOnlyMode,
      {
          {features::kAdblockOnlyModePromptAfterPageReloadsMin.name, "0"},
          {features::kAdblockOnlyModePromptAfterPageReloadsMax.name, "0"},
          {features::kAdblockOnlyModePromptAfterPageReloadsInterval.name, "1s"},
      });

  EXPECT_CALL(*observer_, OnRepeatedReloadsDetected).Times(0);

  NavigateTo(GURL("https://example.com"));
  Reload();
  Reload();
  Reload();
  Reload();
  Reload();
}

TEST_F(CruxShieldsTabHelperUnitTest, TriggerOnRepeatedReloadsDetected) {
  feature_list_.InitAndEnableFeatureWithParameters(
      features::kAdblockOnlyMode,
      {
          {features::kAdblockOnlyModePromptAfterPageReloadsMin.name, "1"},
          {features::kAdblockOnlyModePromptAfterPageReloadsMax.name, "2"},
          {features::kAdblockOnlyModePromptAfterPageReloadsInterval.name, "1s"},
      });

  EXPECT_CALL(*observer_, OnRepeatedReloadsDetected).Times(2);

  NavigateTo(GURL("https://example.com"));
  Reload();
  Reload();
  Reload();
  Reload();
  Reload();
  testing::Mock::VerifyAndClearExpectations(observer_.get());

  // Counter is reset after more than
  // `kAdblockOnlyModePromptAfterPageReloadsInterval` time interval. Fast
  // forward by 2 times to ensure the counter is reset.
  task_environment()->FastForwardBy(
      2 * features::kAdblockOnlyModePromptAfterPageReloadsInterval.Get());

  EXPECT_CALL(*observer_, OnRepeatedReloadsDetected).Times(2);
  Reload();
  Reload();
  Reload();
  Reload();
  Reload();
  testing::Mock::VerifyAndClearExpectations(observer_.get());
}

TEST_F(CruxShieldsTabHelperUnitTest,
       DontTriggerOnRepeatedReloadsDetectedWhenPromptDismissed) {
  feature_list_.InitAndEnableFeatureWithParameters(
      features::kAdblockOnlyMode,
      {
          {features::kAdblockOnlyModePromptAfterPageReloadsMin.name, "1"},
          {features::kAdblockOnlyModePromptAfterPageReloadsMax.name, "2"},
          {features::kAdblockOnlyModePromptAfterPageReloadsInterval.name, "1s"},
      });
  crux_shields_tab_helper_->SetCruxShieldsAdBlockOnlyModePromptDismissed();

  EXPECT_CALL(*observer_, OnRepeatedReloadsDetected).Times(0);

  NavigateTo(GURL("https://example.com"));
  Reload();
  Reload();
  Reload();
  Reload();
  Reload();
}

TEST_F(CruxShieldsTabHelperUnitTest,
       DontShowShieldsDisabledAdBlockOnlyModePromptWhenFeatureDisabled) {
  feature_list_.InitAndDisableFeature(features::kAdblockOnlyMode);

  // Default value of
  // `features::kAdblockOnlyModePromptAfterShieldsDisabledCount` is 5.
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);

  EXPECT_EQ(
      profile_prefs()->GetInteger(crux_shields::prefs::kShieldsDisabledCount),
      0);

  EXPECT_FALSE(crux_shields_tab_helper_
                   ->ShouldShowShieldsDisabledAdBlockOnlyModePrompt());
}

TEST_F(CruxShieldsTabHelperUnitTest,
       DontShowShieldsDisabledAdBlockOnlyModePromptWhenLocaleNotSupported) {
  SetApplicationLocale("fr-FR");

  // Default value of
  // `features::kAdblockOnlyModePromptAfterShieldsDisabledCount` is 5.
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);

  EXPECT_EQ(
      profile_prefs()->GetInteger(crux_shields::prefs::kShieldsDisabledCount),
      0);

  EXPECT_FALSE(crux_shields_tab_helper_
                   ->ShouldShowShieldsDisabledAdBlockOnlyModePrompt());
}

TEST_F(CruxShieldsTabHelperUnitTest,
       DontShowShieldsDisabledAdBlockOnlyModePromptWhenPromptDismissed) {
  feature_list_.InitAndEnableFeatureWithParameters(
      features::kAdblockOnlyMode,
      {
          {features::kAdblockOnlyModePromptAfterShieldsDisabledCount.name, "2"},
      });
  crux_shields_tab_helper_->SetCruxShieldsAdBlockOnlyModePromptDismissed();

  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  EXPECT_FALSE(crux_shields_tab_helper_
                   ->ShouldShowShieldsDisabledAdBlockOnlyModePrompt());
}

TEST_F(CruxShieldsTabHelperUnitTest,
       ShowShieldsDisabledAdBlockOnlyModePrompt) {
  feature_list_.InitAndEnableFeatureWithParameters(
      features::kAdblockOnlyMode,
      {
          {features::kAdblockOnlyModePromptAfterShieldsDisabledCount.name, "2"},
      });

  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  EXPECT_FALSE(crux_shields_tab_helper_
                   ->ShouldShowShieldsDisabledAdBlockOnlyModePrompt());

  crux_shields_tab_helper_->SetCruxShieldsEnabled(false);
  EXPECT_TRUE(crux_shields_tab_helper_
                  ->ShouldShowShieldsDisabledAdBlockOnlyModePrompt());
}

}  // namespace crux_shields
