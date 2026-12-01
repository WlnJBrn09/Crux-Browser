/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/new_tab/new_tab_shows_options.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/constants/webui_url_constants.h"
#include "chrome/common/pref_names.h"
#include "chrome/test/base/testing_browser_process.h"
#include "chrome/test/base/testing_profile.h"
#include "chrome/test/base/testing_profile_manager.h"
#include "components/prefs/pref_service.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "url/url_constants.h"

class CruxNewTabTest : public testing::Test {
 public:
  CruxNewTabTest() : manager_(TestingBrowserProcess::GetGlobal()) {}
  ~CruxNewTabTest() override = default;

 protected:
  void SetUp() override {
    ASSERT_TRUE(manager_.SetUp());
  }

  TestingProfileManager* manager() { return &manager_; }

 private:
  content::BrowserTaskEnvironment task_environment_;
  TestingProfileManager manager_;
};

TEST_F(CruxNewTabTest, BasicTest) {
  Profile* profile = manager()->CreateTestingProfile("Test 1");
  Profile* otr_profile =
      profile->GetPrimaryOTRProfile(/*create_if_needed=*/true);
  ASSERT_TRUE(profile);
  ASSERT_TRUE(otr_profile);

  auto* prefs = profile->GetPrefs();

  // Check NTP url is empty for DASHBOARD.
  prefs->SetInteger(
      kNewTabPageShowsOptions,
      static_cast<int>(crux::NewTabPageShowsOptions::kDashboard));
  EXPECT_EQ(GURL(), crux::GetNewTabPageURL(profile));
  EXPECT_EQ(GURL(), crux::GetNewTabPageURL(otr_profile));
  EXPECT_TRUE(crux::ShouldUseNewTabURLForNewTab(profile));
  EXPECT_TRUE(crux::ShouldNewTabShowDashboard(profile));

  // Check NTP url is empty when option is HOMEPAGE and kHomePageIsNewTabPage
  // is true.
  prefs->SetInteger(
      kNewTabPageShowsOptions,
      static_cast<int>(crux::NewTabPageShowsOptions::kHomepage));
  prefs->SetString(prefs::kHomePage, "https://www.brave.com/");
  prefs->SetBoolean(prefs::kHomePageIsNewTabPage, true);
  EXPECT_EQ(GURL(), crux::GetNewTabPageURL(profile));
  EXPECT_EQ(GURL(), crux::GetNewTabPageURL(otr_profile));
  EXPECT_TRUE(crux::ShouldUseNewTabURLForNewTab(profile));
  EXPECT_TRUE(crux::ShouldNewTabShowDashboard(profile));

  // Check NTP url is configured url when option is HOMEPAGE and
  // kHomePageIsNewTabPage is false.
  prefs->SetBoolean(prefs::kHomePageIsNewTabPage, false);
  EXPECT_EQ(GURL("https://www.brave.com/"), crux::GetNewTabPageURL(profile));
  EXPECT_EQ(GURL(), crux::GetNewTabPageURL(otr_profile));
  EXPECT_FALSE(crux::ShouldUseNewTabURLForNewTab(profile));
  EXPECT_FALSE(crux::ShouldNewTabShowDashboard(profile));

  // If homepage url is newtab url, dashboard settings should be shown.
  prefs->SetString(prefs::kHomePage, "chrome://newtab/");
  EXPECT_TRUE(crux::ShouldUseNewTabURLForNewTab(profile));
  EXPECT_TRUE(crux::ShouldNewTabShowDashboard(profile));

  // Check NTP url is used when option is BLANKPAGE.
  // Blank page will go NTP route and CruxNewTabUI will handle it.
  prefs->SetInteger(
      kNewTabPageShowsOptions,
      static_cast<int>(crux::NewTabPageShowsOptions::kBlankpage));
  EXPECT_EQ(GURL(), crux::GetNewTabPageURL(profile));
  EXPECT_EQ(GURL(), crux::GetNewTabPageURL(otr_profile));
  EXPECT_TRUE(crux::ShouldUseNewTabURLForNewTab(profile));
  EXPECT_FALSE(crux::ShouldNewTabShowDashboard(profile));
  EXPECT_TRUE(crux::ShouldNewTabShowBlankpage(profile));
  EXPECT_FALSE(crux::ShouldNewTabShowBlankpage(otr_profile));
}
