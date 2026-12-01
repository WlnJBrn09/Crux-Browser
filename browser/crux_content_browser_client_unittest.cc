/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_content_browser_client.h"

#include "crux/components/crux_search/common/crux_search_utils.h"
#include "crux/components/skus/common/skus_utils.h"
#include "build/build_config.h"
#include "chrome/browser/chrome_content_browser_client.h"
#include "chrome/test/base/testing_browser_process.h"
#include "chrome/test/base/testing_profile.h"
#include "components/prefs/testing_pref_service.h"
#include "content/public/test/browser_task_environment.h"
#include "extensions/buildflags/buildflags.h"
#include "testing/gtest/include/gtest/gtest.h"

#if BUILDFLAG(IS_WIN)
#include "base/test/scoped_os_info_override_win.h"
#include "crux/components/windows_recall/windows_recall.h"
#endif

#if BUILDFLAG(IS_WIN)
static base::test::ScopedOSInfoOverride* g_scoped_win_version = nullptr;
#endif

class CruxContentBrowserClientTest : public testing::Test {
 protected:
  content::BrowserTaskEnvironment task_environment_;
  TestingProfile profile_;
};

TEST_F(CruxContentBrowserClientTest, ResolvesSync) {
  GURL url("chrome://sync/");
  ASSERT_TRUE(
      CruxContentBrowserClient::HandleURLOverrideRewrite(&url, nullptr));
  ASSERT_STREQ(url.spec().c_str(), "chrome://settings/cruxSync");

  GURL url2("chrome://sync/");
  ASSERT_TRUE(
      CruxContentBrowserClient::HandleURLOverrideRewrite(&url2, nullptr));
}

TEST_F(CruxContentBrowserClientTest, ResolvesWelcomePage) {
  GURL url("chrome://welcome/");
  ASSERT_TRUE(
      CruxContentBrowserClient::HandleURLOverrideRewrite(&url, nullptr));
}

TEST_F(CruxContentBrowserClientTest, IsolatedWebAppsAreDisabled) {
  CruxContentBrowserClient client;
  EXPECT_FALSE(client.AreIsolatedWebAppsEnabled(&profile_));
}

TEST_F(CruxContentBrowserClientTest, GetOriginsRequiringDedicatedProcess) {
  ChromeContentBrowserClient chrome_client;
  CruxContentBrowserClient client;
  auto chrome_origins = chrome_client.GetOriginsRequiringDedicatedProcess();
  auto crux_origins = client.GetOriginsRequiringDedicatedProcess();

  ASSERT_TRUE(std::all_of(
      crux_origins.begin(), crux_origins.end(),
      [chrome_origins](auto& origin) {
        return std::any_of(chrome_origins.begin(), chrome_origins.end(),
                           [origin](auto& other) {
                             return other.IsSameOriginWith(origin);
                           }) ||
               skus::IsSafeOrigin(origin.GetURL()) ||
               crux_search::IsAllowedHost(origin.GetURL());
      }));
}

class CruxContentBrowserClientWindowsRecallTest
    : public CruxContentBrowserClientTest {
 public:
#if BUILDFLAG(IS_WIN)
  static void SetUpTestSuite() {
    // We need to setup win version override before TestingBrowserProcess is
    // created.
    g_scoped_win_version = new base::test::ScopedOSInfoOverride(
        base::test::ScopedOSInfoOverride::Type::kWin11Home);
  }

  static void TearDownTestSuite() {
    delete g_scoped_win_version;
    g_scoped_win_version = nullptr;
  }
#endif
};

TEST_F(CruxContentBrowserClientWindowsRecallTest, IsWindowsRecallDisabled) {
  CruxContentBrowserClient client;
#if BUILDFLAG(IS_WIN)
  // Pref is registered.
  EXPECT_TRUE(
      TestingBrowserProcess::GetGlobal()
          ->GetTestingLocalState()
          ->FindPreference(windows_recall::prefs::kWindowsRecallDisabled));
  // Disabled by default on Win11 or newer.
  EXPECT_TRUE(client.IsWindowsRecallDisabled());
#else
  EXPECT_FALSE(client.IsWindowsRecallDisabled());
#endif
}
