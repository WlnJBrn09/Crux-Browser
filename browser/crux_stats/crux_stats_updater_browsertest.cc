/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_stats/crux_stats_updater.h"

#include <memory>

#include "base/command_line.h"
#include "base/environment.h"
#include "base/files/file_util.h"
#include "base/path_service.h"
#include "base/run_loop.h"
#include "base/threading/thread_restrictions.h"
#include "base/time/time.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/browser/crux_stats/crux_stats_updater_params.h"
#include "crux/browser/crux_stats/switches.h"
#include "crux/components/crux_referrals/browser/crux_referrals_service.h"
#include "crux/components/crux_referrals/common/pref_names.h"
#include "crux/components/constants/pref_names.h"
#include "build/build_config.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/common/chrome_paths.h"
#include "chrome/test/base/platform_browser_test.h"
#include "components/prefs/testing_pref_service.h"
#include "content/public/test/browser_test.h"
#include "net/base/url_util.h"
#include "net/test/embedded_test_server/http_request.h"
#include "net/test/embedded_test_server/http_response.h"

#if !BUILDFLAG(IS_ANDROID)
#endif

namespace {

// Request handler for stats and referral updates. The response this returns
// doesn't represent a valid update server response, but it's sufficient for
// testing purposes as we're not interested in the contents of the
// response.
std::unique_ptr<net::test_server::HttpResponse> HandleRequestForStats(
    const net::test_server::HttpRequest& request) {
  std::unique_ptr<net::test_server::BasicHttpResponse> http_response(
      new net::test_server::BasicHttpResponse());
  if (request.relative_url == "//promo/initialize/nonua") {
    // We need a download id to make promo initialization happy
    http_response->set_code(net::HTTP_OK);
    http_response->set_content("{\"download_id\":\"keur123\"}");
    http_response->set_content_type("application/json");
  } else {
    http_response->set_code(net::HTTP_OK);
    http_response->set_content_type("text/html");
    http_response->set_content("<html><head></head></html>");
  }
  return std::move(http_response);
}

}  // anonymous namespace

class CruxStatsUpdaterBrowserTest : public PlatformBrowserTest {
 public:
  void SetUp() override {
    auto referral_initialized_callback = base::BindRepeating(
        &CruxStatsUpdaterBrowserTest::OnReferralInitialized,
        base::Unretained(this));
    crux::CruxReferralsService::SetReferralInitializedCallbackForTesting(
        &referral_initialized_callback);

    auto stats_updated_callback = base::BindRepeating(
        &CruxStatsUpdaterBrowserTest::OnStandardStatsUpdated,
        base::Unretained(this));
    crux_stats::CruxStatsUpdater::SetStatsUpdatedCallbackForTesting(
        &stats_updated_callback);

    PlatformBrowserTest::SetUp();
  }

  void TearDown() override {
    crux::CruxReferralsService::SetReferralInitializedCallbackForTesting(
        nullptr);
    crux_stats::CruxStatsUpdater::SetStatsUpdatedCallbackForTesting(nullptr);
    PlatformBrowserTest::TearDown();
  }

  void SetUpCommandLine(base::CommandLine* command_line) override {
    embedded_test_server()->RegisterRequestHandler(
        base::BindRepeating(&HandleRequestForStats));
    ASSERT_TRUE(embedded_test_server()->Start());
    command_line->AppendSwitchASCII(
        crux_stats::switches::kCruxStatsUpdaterServer,
        embedded_test_server()->base_url().spec());
    SetBaseUpdateURLForTest();
  }

  void SetBaseUpdateURLForTest() {
    auto env = base::Environment::Create();
    env->SetVar("CRUX_REFERRALS_SERVER",
                embedded_test_server()->base_url().spec());
  }

  GURL GetUpdateURL() const { return update_url_; }

  void OnReferralInitialized(const std::string& referral_code) {
    if (wait_for_referral_initialized_loop_) {
      wait_for_referral_initialized_loop_->Quit();
    }

    on_referral_initialized_ = true;
    referral_code_ = referral_code;
  }

  void WaitForReferralInitializeCallback() {
    if (wait_for_referral_initialized_loop_ || on_referral_initialized_) {
      return;
    }

    wait_for_referral_initialized_loop_ = std::make_unique<base::RunLoop>();
    wait_for_referral_initialized_loop_->Run();
  }

  void OnStandardStatsUpdated(const GURL& update_url) {
    if (wait_for_standard_stats_updated_loop_) {
      wait_for_standard_stats_updated_loop_->Quit();
    }

    on_standard_stats_updated_ = true;
    update_url_ = update_url;
  }

  void WaitForStandardStatsUpdatedCallback() {
    if (wait_for_standard_stats_updated_loop_ || on_standard_stats_updated_) {
      return;
    }

    wait_for_standard_stats_updated_loop_ = std::make_unique<base::RunLoop>();
    wait_for_standard_stats_updated_loop_->Run();
  }
 private:
  std::unique_ptr<base::RunLoop> wait_for_referral_initialized_loop_;
  std::unique_ptr<base::RunLoop> wait_for_standard_stats_updated_loop_;

  std::string referral_code_;
  GURL update_url_;

  bool on_referral_initialized_ = false;
  bool on_standard_stats_updated_ = false;
};

// Run the stats updater and verify that it sets the first check preference
IN_PROC_BROWSER_TEST_F(CruxStatsUpdaterBrowserTest,
                       StatsUpdaterSetsFirstCheckPreference) {
  WaitForReferralInitializeCallback();
  WaitForStandardStatsUpdatedCallback();

  EXPECT_EQ(GetUpdateURL().path(), "//1/usage/crux-core");

  // First check preference should now be true
  EXPECT_TRUE(g_browser_process->local_state()->GetBoolean(kFirstCheckMade));
}
// Run the stats updater with no active referral and verify that the
// update url specifies the default referral code
IN_PROC_BROWSER_TEST_F(CruxStatsUpdaterBrowserTest,
                       StatsUpdaterStartupPingWithDefaultReferralCode) {
  WaitForReferralInitializeCallback();
  WaitForStandardStatsUpdatedCallback();

  // Promo code file preference should now be true
  EXPECT_TRUE(
      g_browser_process->local_state()->GetBoolean(kReferralInitialization));

  // Verify that update url is valid
  const GURL update_url = GetUpdateURL();
  EXPECT_TRUE(update_url.is_valid());

  // Verify that daily parameter is true
  std::string query_value;
  EXPECT_TRUE(net::GetValueForKeyInQuery(update_url, "daily", &query_value));
  EXPECT_EQ(query_value, "true");

  // Verify that there is no referral code
  EXPECT_TRUE(net::GetValueForKeyInQuery(update_url, "ref", &query_value));
  EXPECT_EQ(query_value, "BRV001");
}

class CruxStatsUpdaterReferralCodeBrowserTest
    : public CruxStatsUpdaterBrowserTest {
 public:
  void SetUp() override {
    ASSERT_TRUE(dir.CreateUniqueTempDir());
    const base::FilePath promo_code_file =
        dir.GetPath().AppendASCII("promoCode");
    WritePromoCodeFile(promo_code_file, referral_code());
    crux::CruxReferralsService::SetPromoFilePathForTesting(promo_code_file);
    CruxStatsUpdaterBrowserTest::SetUp();
  }

  void TearDown() override {
    CruxStatsUpdaterBrowserTest::TearDown();
    crux::CruxReferralsService::SetPromoFilePathForTesting(base::FilePath());
  }

  void WritePromoCodeFile(const base::FilePath& promo_code_file,
                          const std::string& referral_code) {
    base::ScopedAllowBlockingForTesting allow_blocking;
    base::WriteFile(promo_code_file, referral_code);
  }

  const std::string referral_code() { return "FOO123"; }

 private:
  base::ScopedTempDir dir;
};

// Run the stats updater with an active referral and verify that the
// update url includes the referral code
IN_PROC_BROWSER_TEST_F(CruxStatsUpdaterReferralCodeBrowserTest,
                       StatsUpdaterStartupPingWithReferralCode) {
  WaitForReferralInitializeCallback();
  WaitForStandardStatsUpdatedCallback();

  // Promo code file preference should now be true
  EXPECT_TRUE(
      g_browser_process->local_state()->GetBoolean(kReferralInitialization));

  // Verify that update url is valid
  const GURL update_url = GetUpdateURL();
  EXPECT_TRUE(update_url.is_valid());

  // Verify that daily parameter is true
  std::string query_value;
  EXPECT_TRUE(net::GetValueForKeyInQuery(update_url, "daily", &query_value));
  EXPECT_EQ(query_value, "true");

  // Verify that the expected referral code is present
  EXPECT_TRUE(net::GetValueForKeyInQuery(update_url, "ref", &query_value));
  EXPECT_EQ(query_value, referral_code());
}
