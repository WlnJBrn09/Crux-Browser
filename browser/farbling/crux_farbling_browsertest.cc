// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "base/files/file_util.h"
#include "base/path_service.h"
#include "base/threading/thread_restrictions.h"
#include "crux/browser/crux_shields/crux_shields_settings_service_factory.h"
#include "crux/components/crux_shields/core/browser/crux_shields_settings_service.h"
#include "crux/components/crux_shields/core/browser/crux_shields_test_utils.h"
#include "crux/components/crux_shields/core/browser/crux_shields_utils.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/constants/crux_paths.h"
#include "crux/components/webcompat/core/common/features.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/profiles/profile_manager.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/ui_test_utils.h"
#include "components/content_settings/core/browser/host_content_settings_map.h"
#include "content/public/test/browser_test.h"
#include "content/public/test/browser_test_utils.h"
#include "net/dns/mock_host_resolver.h"

namespace {

inline constexpr char kGetPluginsAsStringScript[] =
    "Array.from(navigator.plugins).map(p => p.name).join(',');";
inline constexpr char kNavigatorPluginsFilename[] = "navigator_plugins.txt";

}  // namespace

class CruxFarblingBrowserTest : public InProcessBrowserTest,
                                 public testing::WithParamInterface<bool> {
 public:
  CruxFarblingBrowserTest() {
    if (GetParam()) {
      scoped_feature_list_.InitWithFeatures(
          {webcompat::features::kCruxWebcompatExceptionsService,
           crux_shields::features::kCruxFarblingTokenReset},
          {});
    } else {
      scoped_feature_list_.InitWithFeatures(
          {webcompat::features::kCruxWebcompatExceptionsService},
          {crux_shields::features::kCruxFarblingTokenReset});
    }
  }

  void SetUpOnMainThread() override {
    InProcessBrowserTest::SetUpOnMainThread();

    host_resolver()->AddRule("*", "127.0.0.1");
    content::SetupCrossSiteRedirector(embedded_test_server());

    base::FilePath test_data_dir =
        base::PathService::CheckedGet(crux::DIR_TEST_DATA);
    embedded_test_server()->ServeFilesFromDirectory(test_data_dir);

    ASSERT_TRUE(embedded_test_server()->Start());

    top_level_page_url_ = embedded_test_server()->GetURL("a.com", "/");
    farbling_url_ = embedded_test_server()->GetURL("a.com", "/simple.html");
  }

  const GURL& farbling_url() { return farbling_url_; }

  // A convinient function to return the underlying feature flag value to avoid
  // writing GetParam from within the test body which adds an extra layer of
  // parsing for readers
  bool IsFarblingTokenResetEnabled() const { return GetParam(); }

  HostContentSettingsMap* content_settings() {
    return HostContentSettingsMapFactory::GetForProfile(
        browser()->GetProfile());
  }

  content::WebContents* contents() {
    return browser()->tab_strip_model()->GetActiveWebContents();
  }

 private:
  // By default farbling tokens are stable in tests. Passing 0 makes farbling
  // tokens be random even in tests.
  crux_shields::ScopedStableFarblingTokensForTesting
      scoped_random_farbling_tokens_{0, base::Token()};
  base::test::ScopedFeatureList scoped_feature_list_;
  GURL top_level_page_url_;
  GURL farbling_url_;
};

INSTANTIATE_TEST_SUITE_P(
    /* no prefix */,
    CruxFarblingBrowserTest,
    testing::Bool(),
    [](const testing::TestParamInfo<bool>& info) {
      return info.param ? "CruxFarblingBrowserTest_FarblingTokenResetEnabled"
                        : "CruxFarblingBrowserTest_FarblingTokenResetDisabled";
    });

IN_PROC_BROWSER_TEST_P(CruxFarblingBrowserTest, NavigatorPluginsAreFarbled) {
  // This removes the random noise added from the global seed.
  crux_shields::ScopedStableFarblingTokensForTesting
      scoped_stable_farbling_tokens{1, base::Token(0, 1)};

  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), farbling_url()));
  auto plugins_str = content::EvalJs(contents(), kGetPluginsAsStringScript);
  if (IsFarblingTokenResetEnabled()) {
    EXPECT_EQ(
        plugins_str,
        "Microsoft Edge PDF Viewer,yhQIMlx3,Online com.adobe.pdf "
        "plug-in,Chromium PDF Viewer,WebKit built-in PDF,PDF Viewer,FKNGi47");
  } else {
    EXPECT_EQ(plugins_str,
              "4cOuf2jw,Microsoft Edge PDF Viewer,Chromium PDF Viewer,PDF "
              "Viewer,HqVxgvf,Online PDF Viewer,WebKit built-in PDF");
  }
}

IN_PROC_BROWSER_TEST_P(CruxFarblingBrowserTest,
                       PRE_FarblingTokenBehaviourAfterRestart) {
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), farbling_url()));
  auto plugins_str = content::EvalJs(contents(), kGetPluginsAsStringScript);
  EXPECT_NE(plugins_str, "");
  // Write the current plugins list to a file in the profile directory.
  base::ScopedAllowBlockingForTesting allow_blocking;
  base::FilePath temp_dir = browser()->GetProfile()->GetPath();
  base::FilePath output_file = temp_dir.AppendASCII(kNavigatorPluginsFilename);
  std::string result = plugins_str.ExtractString();
  base::WriteFile(output_file, result);
}

IN_PROC_BROWSER_TEST_P(CruxFarblingBrowserTest,
                       FarblingTokenBehaviourAfterRestart) {
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), farbling_url()));
  auto plugins_str = content::EvalJs(contents(), kGetPluginsAsStringScript);
  EXPECT_NE(plugins_str, "");
  // Read the plugins list from a file in the profile directory.
  base::ScopedAllowBlockingForTesting allow_blocking;
  base::FilePath temp_dir = browser()->GetProfile()->GetPath();
  base::FilePath input_file = temp_dir.AppendASCII(kNavigatorPluginsFilename);
  std::string previous_value;
  EXPECT_TRUE(base::ReadFileToString(input_file, &previous_value));
  // Compare the plugins list from the previous launch.
  if (IsFarblingTokenResetEnabled()) {
    EXPECT_NE(plugins_str, previous_value);
  } else {
    EXPECT_EQ(plugins_str, previous_value);
  }
}

IN_PROC_BROWSER_TEST_P(CruxFarblingBrowserTest,
                       FarblingTokenIsClearedAfterWebsiteClear) {
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), farbling_url()));
  const std::string plugins_before_cleanup =
      content::EvalJs(contents(), kGetPluginsAsStringScript).ExtractString();

  // Ensure that the farbling token is stable while the website data is not
  // cleared.
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), farbling_url()));
  EXPECT_EQ(content::EvalJs(contents(), kGetPluginsAsStringScript),
            plugins_before_cleanup);

  // Clear the website data.
  content_settings()->ClearSettingsForOneType(
      ContentSettingsType::CRUX_SHIELDS_METADATA);

  // A new token should be generated.
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), farbling_url()));
  EXPECT_NE(content::EvalJs(contents(), kGetPluginsAsStringScript),
            plugins_before_cleanup);
}

IN_PROC_BROWSER_TEST_P(CruxFarblingBrowserTest,
                       CheckBetweenNormalAndIncognitoProfile) {
  auto* profile1 = browser()->GetProfile();
  auto* incognito_profile = CreateIncognitoBrowser(profile1)->GetProfile();

  auto* shields_settings_service =
      CruxShieldsSettingsServiceFactory::GetForProfile(profile1);
  ASSERT_TRUE(shields_settings_service);

  auto* shields_settings_service_incognito =
      CruxShieldsSettingsServiceFactory::GetForProfile(incognito_profile);
  ASSERT_TRUE(shields_settings_service_incognito);

  // Compare the state of the PRNGs.
  crux_shields::FarblingPRNG prng;
  crux_shields::FarblingPRNG prng_incognito;
  EXPECT_TRUE(shields_settings_service->MakePseudoRandomGeneratorForURL(
      farbling_url(), {}, &prng));
  EXPECT_TRUE(
      shields_settings_service_incognito->MakePseudoRandomGeneratorForURL(
          farbling_url(), {}, &prng_incognito));
  EXPECT_NE(prng, prng_incognito);

  // Compare the farbling tokens.
  const auto farbling_token =
      CruxShieldsSettingsServiceFactory::GetForProfile(profile1)
          ->GetFarblingToken(farbling_url(), {});
  const auto farbling_token_incognito =
      CruxShieldsSettingsServiceFactory::GetForProfile(incognito_profile)
          ->GetFarblingToken(farbling_url(), {});
  EXPECT_FALSE(farbling_token.is_zero());
  EXPECT_FALSE(farbling_token_incognito.is_zero());
  EXPECT_NE(farbling_token, farbling_token_incognito);
}

IN_PROC_BROWSER_TEST_P(CruxFarblingBrowserTest, CheckBetweenTwoProfiles) {
  auto* profile_1 = browser()->GetProfile();
  ASSERT_TRUE(profile_1);

  // Create another profile.
  ProfileManager* profile_manager = g_browser_process->profile_manager();
  ASSERT_TRUE(profile_manager);
  base::FilePath dest_path = profile_manager->user_data_dir();
  dest_path = dest_path.Append(FILE_PATH_LITERAL("Profile2"));
  Profile* profile_2 = nullptr;
  {
    base::ScopedAllowBlockingForTesting allow_blocking;
    profile_2 = profile_manager->GetProfile(dest_path);
  }
  ASSERT_TRUE(profile_2);
  auto* browser_2 = CreateBrowser(profile_2);
  ASSERT_TRUE(browser_2);

  auto* shields_settings_service_profile_1 =
      CruxShieldsSettingsServiceFactory::GetForProfile(profile_1);
  ASSERT_TRUE(shields_settings_service_profile_1);

  auto* shields_settings_service_profile_2 =
      CruxShieldsSettingsServiceFactory::GetForProfile(profile_2);
  ASSERT_TRUE(shields_settings_service_profile_2);

  // Compare the state of the PRNGs.
  crux_shields::FarblingPRNG prng_1;
  crux_shields::FarblingPRNG prng_2;
  EXPECT_TRUE(
      shields_settings_service_profile_1->MakePseudoRandomGeneratorForURL(
          farbling_url(), {}, &prng_1));
  EXPECT_TRUE(
      shields_settings_service_profile_2->MakePseudoRandomGeneratorForURL(
          farbling_url(), {}, &prng_2));
  EXPECT_NE(prng_1, prng_2);

  // Compare the farbling tokens.
  const auto farbling_token_1 =
      CruxShieldsSettingsServiceFactory::GetForProfile(profile_1)
          ->GetFarblingToken(farbling_url(), {});
  const auto farbling_token_2 =
      CruxShieldsSettingsServiceFactory::GetForProfile(profile_2)
          ->GetFarblingToken(farbling_url(), {});
  EXPECT_FALSE(farbling_token_1.is_zero());
  EXPECT_FALSE(farbling_token_2.is_zero());
  EXPECT_NE(farbling_token_1, farbling_token_2);
}
