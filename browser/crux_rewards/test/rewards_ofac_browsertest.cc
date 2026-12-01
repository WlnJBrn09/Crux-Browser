/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/app/crux_command_ids.h"
#include "crux/browser/crux_rewards/rewards_service_factory.h"
#include "crux/browser/crux_rewards/rewards_util.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_rewards/content/rewards_service.h"
#include "crux/components/crux_rewards/core/rewards_util.h"
#include "crux/components/l10n/common/test/scoped_default_locale.h"
#include "chrome/browser/ui/browser_command_controller.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/ui_test_utils.h"
#include "components/prefs/pref_service.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/web_contents.h"
#include "content/public/test/browser_test.h"
#include "content/public/test/browser_test_utils.h"
#include "url/gurl.h"

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/crux_ads/ads_service_factory.h"
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

namespace crux_rewards {

class CruxRewardsOFACTest : public InProcessBrowserTest {
 public:
  CruxRewardsOFACTest() = default;
  ~CruxRewardsOFACTest() override = default;

  content::WebContents* web_contents() const {
    return browser()->tab_strip_model()->GetActiveWebContents();
  }

  content::BrowserContext* browser_context() {
    return web_contents()->GetBrowserContext();
  }

  Profile* profile() { return browser()->GetProfile(); }

  PrefService* prefs() { return user_prefs::UserPrefs::Get(browser_context()); }
};

// Verify that crux_rewards::IsSupported works correctly based on the locale.
IN_PROC_BROWSER_TEST_F(CruxRewardsOFACTest, IsCruxRewardsDisabled) {
  {
    const crux_l10n::test::ScopedDefaultLocale locale("en_CA");  // "Canada"
    EXPECT_FALSE(IsUnsupportedRegion());
    EXPECT_TRUE(crux_rewards::IsSupported(prefs()));
    EXPECT_TRUE(crux_rewards::IsSupported(
        prefs(), crux_rewards::IsSupportedOptions::kSkipRegionCheck));
    EXPECT_TRUE(crux_rewards::IsSupportedForProfile(profile()));
    EXPECT_TRUE(crux_rewards::IsSupportedForProfile(
        profile(), crux_rewards::IsSupportedOptions::kSkipRegionCheck));
  }
  {
    const crux_l10n::test::ScopedDefaultLocale locale("es_CU");  // "Cuba"
    EXPECT_TRUE(IsUnsupportedRegion());
    EXPECT_FALSE(crux_rewards::IsSupported(prefs()));
    EXPECT_TRUE(crux_rewards::IsSupported(
        prefs(), crux_rewards::IsSupportedOptions::kSkipRegionCheck));
    EXPECT_FALSE(crux_rewards::IsSupportedForProfile(profile()));
    EXPECT_TRUE(crux_rewards::IsSupportedForProfile(
        profile(), crux_rewards::IsSupportedOptions::kSkipRegionCheck));
  }
}

// Verify that the Rewards service is not created in an OFAC sanctioned region.
IN_PROC_BROWSER_TEST_F(CruxRewardsOFACTest, GetRewardsAndAdsServices) {
  {
    const crux_l10n::test::ScopedDefaultLocale locale("en_CA");  // "Canada"
    EXPECT_NE(crux_rewards::RewardsServiceFactory::GetForProfile(GetProfile()),
              nullptr);
#if BUILDFLAG(ENABLE_CRUX_ADS)
    EXPECT_NE(crux_ads::AdsServiceFactory::GetForProfile(GetProfile()),
              nullptr);
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
  }

  {
    const crux_l10n::test::ScopedDefaultLocale locale("es_CU");  // "Cuba"
    EXPECT_EQ(crux_rewards::RewardsServiceFactory::GetForProfile(GetProfile()),
              nullptr);
  }
}

// Verify that Rewards menu item is enabled in the app menu even when in an OFAC
// sanctioned region.
IN_PROC_BROWSER_TEST_F(CruxRewardsOFACTest, AppMenuItemEnabled) {
  auto* command_controller = chrome::BrowserCommandController::From(browser());
  {
    const crux_l10n::test::ScopedDefaultLocale locale("en_CA");  // "Canada"
    EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_REWARDS));
  }
  {
    const crux_l10n::test::ScopedDefaultLocale locale("es_CU");  // "Cuba"
    EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_REWARDS));
  }
}

// Verify that crux://rewards page is reachable even when  in an OFAC
// sanctioned region.
IN_PROC_BROWSER_TEST_F(CruxRewardsOFACTest, RewardsPagesAccess) {
  const GURL url("chrome://rewards");
  {
    const crux_l10n::test::ScopedDefaultLocale locale("es_CU");  // "Cuba"
    auto* rfh = ui_test_utils::NavigateToURL(browser(), url);
    ASSERT_TRUE(rfh);
    EXPECT_FALSE(rfh->IsErrorDocument());
  }
}

}  // namespace crux_rewards
