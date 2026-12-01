/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/app/crux_command_ids.h"
#include "crux/browser/crux_rewards/rewards_service_factory.h"
#include "crux/browser/crux_rewards/rewards_util.h"
#include "crux/browser/ui/views/crux_actions/crux_actions_container.h"
#include "crux/browser/ui/views/crux_actions/crux_rewards_action_view.h"
#include "crux/browser/ui/views/location_bar/crux_location_bar_view.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_rewards/content/rewards_service.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/crux_rewards/core/rewards_util.h"
#include "chrome/browser/ui/browser_command_controller.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/ui_test_utils.h"
#include "components/policy/core/browser/browser_policy_connector.h"
#include "components/policy/core/common/mock_configuration_policy_provider.h"
#include "components/policy/core/common/policy_map.h"
#include "components/policy/policy_constants.h"
#include "components/prefs/pref_service.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/web_contents.h"
#include "content/public/test/browser_test.h"
#include "content/public/test/browser_test_utils.h"
#include "content/public/test/navigation_handle_observer.h"
#include "third_party/abseil-cpp/absl/strings/str_format.h"
#include "url/gurl.h"

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/crux_ads/ads_service_factory.h"
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

namespace policy {

class CruxRewardsPolicyTest : public InProcessBrowserTest,
                               public ::testing::WithParamInterface<bool> {
 public:
  CruxRewardsPolicyTest() = default;
  ~CruxRewardsPolicyTest() override = default;

  void SetUpInProcessBrowserTestFixture() override {
    EXPECT_CALL(provider_, IsInitializationComplete(testing::_))
        .WillRepeatedly(testing::Return(true));
    BrowserPolicyConnector::SetPolicyProviderForTesting(&provider_);
    PolicyMap policies;
    policies.Set(key::kCruxRewardsDisabled, POLICY_LEVEL_MANDATORY,
                 POLICY_SCOPE_USER, POLICY_SOURCE_PLATFORM,
                 base::Value(IsCruxRewardsDisabledTest()), nullptr);
    provider_.UpdateChromePolicy(policies);
  }

  bool IsCruxRewardsDisabledTest() { return GetParam(); }

  content::WebContents* web_contents() const {
    return browser()->tab_strip_model()->GetActiveWebContents();
  }

  content::BrowserContext* browser_context() {
    return web_contents()->GetBrowserContext();
  }

  Profile* profile() { return browser()->GetProfile(); }

  PrefService* prefs() { return user_prefs::UserPrefs::Get(browser_context()); }

 private:
  MockConfigurationPolicyProvider provider_;
};

// Verify that crux_rewards::IsDisabledByPolicy works correctly based on the
// preference set by the policy.
IN_PROC_BROWSER_TEST_P(CruxRewardsPolicyTest, IsCruxRewardsDisabled) {
  EXPECT_TRUE(prefs()->FindPreference(crux_rewards::prefs::kDisabledByPolicy));
  if (IsCruxRewardsDisabledTest()) {
    EXPECT_TRUE(prefs()->GetBoolean(crux_rewards::prefs::kDisabledByPolicy));
    EXPECT_FALSE(crux_rewards::IsSupported(prefs()));
    EXPECT_FALSE(crux_rewards::IsSupportedForProfile(profile()));
  } else {
    EXPECT_FALSE(prefs()->GetBoolean(crux_rewards::prefs::kDisabledByPolicy));
    EXPECT_TRUE(crux_rewards::IsSupported(prefs()));
    EXPECT_TRUE(crux_rewards::IsSupportedForProfile(profile()));
  }
}

// Verify that the Rewards service is not created when Crux Rewards are
// disabled by policy, and that the Ads service is always created for regular
// profiles regardless of the Rewards policy.
IN_PROC_BROWSER_TEST_P(CruxRewardsPolicyTest, GetRewardsAndAdsServices) {
  if (IsCruxRewardsDisabledTest()) {
    EXPECT_EQ(crux_rewards::RewardsServiceFactory::GetForProfile(GetProfile()),
              nullptr);
  } else {
    EXPECT_NE(crux_rewards::RewardsServiceFactory::GetForProfile(GetProfile()),
              nullptr);
  }
#if BUILDFLAG(ENABLE_CRUX_ADS)
  EXPECT_NE(crux_ads::AdsServiceFactory::GetForProfile(GetProfile()), nullptr);
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
}

// Verify that Rewards menu item isn't enabled in the app menu when Crux
// Rewards are disabled by policy.
IN_PROC_BROWSER_TEST_P(CruxRewardsPolicyTest, AppMenuItemDisabled) {
  auto* command_controller = chrome::BrowserCommandController::From(browser());
  if (IsCruxRewardsDisabledTest()) {
    EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_REWARDS));
  } else {
    EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_REWARDS));
  }
}

// Verify that crux://rewards and crux://rewards-internals pages aren't
// reachable when Crux Rewards are disabled by policy.
IN_PROC_BROWSER_TEST_P(CruxRewardsPolicyTest, RewardsPagesAccess) {
  for (const auto& url :
       {GURL("chrome://rewards"), GURL("chrome://rewards-internals")}) {
    SCOPED_TRACE(testing::Message() << "url=" << url);
    auto* rfh = ui_test_utils::NavigateToURL(browser(), url);
    ASSERT_TRUE(rfh);
    EXPECT_EQ(IsCruxRewardsDisabledTest(), rfh->IsErrorDocument());
  }
}

#if BUILDFLAG(ENABLE_CRUX_ADS)
// Verify that crux://ads-internals isn't reachable when Crux Rewards are
// disabled by policy.
IN_PROC_BROWSER_TEST_P(CruxRewardsPolicyTest, AdsInternalsPageAccess) {
  auto* rfh =
      ui_test_utils::NavigateToURL(browser(), GURL("chrome://ads-internals"));
  ASSERT_TRUE(rfh);
  EXPECT_EQ(IsCruxRewardsDisabledTest(), rfh->IsErrorDocument());
}
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

// Verify that Crux Rewards icon is not shown in the location bar when Crux
// Rewards are disabled by policy.
IN_PROC_BROWSER_TEST_P(CruxRewardsPolicyTest, RewardsIconIsHidden) {
  const auto* browser_view = BrowserView::GetBrowserViewForBrowser(browser());
  ASSERT_NE(browser_view, nullptr);
  const auto* crux_location_bar_view =
      static_cast<CruxLocationBarView*>(browser_view->GetLocationBarView());
  ASSERT_NE(crux_location_bar_view, nullptr);
  const auto* crux_actions = crux_location_bar_view->crux_actions_.get();
  ASSERT_NE(crux_actions, nullptr);
  EXPECT_TRUE(
      prefs()->GetBoolean(crux_rewards::prefs::kShowLocationBarButton));
  if (IsCruxRewardsDisabledTest()) {
    EXPECT_FALSE(crux_actions->rewards_action_btn_->GetVisible());
  } else {
    EXPECT_TRUE(crux_actions->rewards_action_btn_->GetVisible());
  }
}

INSTANTIATE_TEST_SUITE_P(
    CruxRewardsPolicyTest,
    CruxRewardsPolicyTest,
    ::testing::Bool(),
    [](const testing::TestParamInfo<CruxRewardsPolicyTest::ParamType>& info) {
      return absl::StrFormat("CruxRewards_%sByPolicy",
                             info.param ? "Disabled" : "NotDisabled");
    });

}  // namespace policy
