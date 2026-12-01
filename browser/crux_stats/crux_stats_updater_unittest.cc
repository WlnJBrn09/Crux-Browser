/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_stats/crux_stats_updater.h"

#include <cstddef>
#include <memory>
#include <string>
#include <utility>

#include "base/command_line.h"
#include "base/files/scoped_temp_dir.h"
#include "base/memory/scoped_refptr.h"
#include "base/strings/string_split.h"
#include "base/test/bind.h"
#include "base/test/metrics/histogram_tester.h"
#include "base/test/scoped_feature_list.h"
#include "base/time/time.h"
#include "crux/browser/crux_stats/crux_stats_updater_params.h"
#include "crux/browser/crux_stats/features.h"
#include "crux/browser/serp_metrics/serp_metrics_all_profiles_aggregator_mock.h"
#include "crux/components/crux_referrals/browser/crux_referrals_service.h"
#include "crux/components/crux_referrals/common/pref_names.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/misc_metrics/general_browser_usage.h"
#include "crux/components/serp_metrics/pref_names.h"
#include "build/build_config.h"
#include "chrome/browser/prefs/browser_prefs.h"
#include "chrome/browser/profiles/profile_attributes_storage.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "content/public/common/content_switches.h"
#include "content/public/test/browser_task_environment.h"
#include "net/base/url_util.h"
#include "services/network/public/cpp/weak_wrapper_shared_url_loader_factory.h"
#include "services/network/test/test_url_loader_factory.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "ui/gfx/switches.h"

using testing::HasSubstr;

// npm run test -- crux_unit_tests --filter=CruxStatsUpdaterTest.*

constexpr char kYesterday[] = "2018-06-21";
constexpr char kToday[] = "2018-06-22";
constexpr char kTomorrow[] = "2018-06-23";

constexpr int kLastWeek = 24;
constexpr int kThisWeek = 25;
constexpr int kNextWeek = 26;

constexpr int kLastMonth = 5;
constexpr int kThisMonth = 6;
constexpr int kNextMonth = 7;

class CruxStatsUpdaterTest : public testing::Test {
 public:
  CruxStatsUpdaterTest()
      : task_environment_(base::test::TaskEnvironment::TimeSource::MOCK_TIME),
        shared_url_loader_factory_(
            base::MakeRefCounted<network::WeakWrapperSharedURLLoaderFactory>(
                &url_loader_factory_)) {}
  ~CruxStatsUpdaterTest() override = default;

  void SetUp() override {
#if BUILDFLAG(IS_ANDROID)
    task_environment_.AdvanceClock(base::Days(2));
#else
    base::Time future_mock_time;
    if (base::Time::FromString("3000-01-04", &future_mock_time)) {
      task_environment_.AdvanceClock(future_mock_time - base::Time::Now());
    }
#endif
    task_environment_.AdvanceClock(base::Minutes(30));

    crux_stats::RegisterLocalStatePrefs(testing_local_state_.registry());
    testing_local_state_.registry()->RegisterBooleanPref(kStatsReportingEnabled,
                                                         true);
    misc_metrics::GeneralBrowserUsage::RegisterPrefs(
        testing_local_state_.registry());
    crux::RegisterPrefsForCruxReferralsService(
        testing_local_state_.registry());

    SetCurrentTimeForTest(base::Time());
    crux_stats::CruxStatsUpdaterParams::SetFirstRunForTest(true);
  }

  void TearDown() override {
    crux_stats_updater_ = nullptr;
    crux_stats::CruxStatsUpdaterParams::SetFirstRunForTest(false);
    SetCurrentTimeForTest(base::Time());
  }

  PrefService* GetLocalState() { return &testing_local_state_; }
  PrefRegistrySimple* GetLocalStateRegistry() {
    return testing_local_state_.registry();
  }
  PrefService* GetPrefs() { return &testing_prefs_; }
  std::unique_ptr<crux_stats::CruxStatsUpdaterParams> BuildUpdaterParams() {
    return std::make_unique<crux_stats::CruxStatsUpdaterParams>(
        GetLocalState());
  }

  void SetCurrentTimeForTest(const base::Time& current_time) {
    crux_stats::CruxStatsUpdaterParams::SetCurrentTimeForTest(current_time);
  }

 protected:
  content::BrowserTaskEnvironment task_environment_;
  base::test::ScopedFeatureList scoped_feature_list_;
  network::TestURLLoaderFactory url_loader_factory_;
  scoped_refptr<network::SharedURLLoaderFactory> shared_url_loader_factory_;
  base::HistogramTester histogram_tester_;
  std::unique_ptr<crux_stats::CruxStatsUpdater> crux_stats_updater_;

  void SetupStatsUpdater(
      crux_stats::CruxStatsUpdater::StatsUpdatedCallback* update_cb) {
    url_loader_factory_.SetInterceptor(base::BindLambdaForTesting(
        [&](const network::ResourceRequest& request) {
          url_loader_factory_.ClearResponses();
          url_loader_factory_.AddResponse(request.url.spec(), "{\"ok\":1}");
          EXPECT_EQ(request.url.spec().find("https://localhost:8443"),
                    (size_t)0);
        }));
    crux_stats_updater_ = std::make_unique<crux_stats::CruxStatsUpdater>(
        GetLocalState(),
        /*profile_manager*/ nullptr);
    crux_stats_updater_->SetURLLoaderFactoryForTesting(
        shared_url_loader_factory_);
    crux_stats_updater_->SetStatsUpdatedCallbackForTesting(update_cb);
    crux_stats_updater_->SetUsageServerForTesting("https://localhost:8443");
  }

 private:
  TestingPrefServiceSimple testing_local_state_;
  TestingPrefServiceSimple testing_prefs_;
};

TEST_F(CruxStatsUpdaterTest, IsDailyUpdateNeededLastCheckedYesterday) {
  GetLocalState()->SetString(kLastCheckYMD, kYesterday);

  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  EXPECT_EQ(crux_stats_updater_params.GetDailyParam(), "true");
  crux_stats_updater_params.SavePrefs();

  EXPECT_EQ(GetLocalState()->GetString(kLastCheckYMD), kToday);
}

TEST_F(CruxStatsUpdaterTest, IsDailyUpdateNeededLastCheckedToday) {
  GetLocalState()->SetString(kLastCheckYMD, kToday);

  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  EXPECT_EQ(crux_stats_updater_params.GetDailyParam(), "false");
  crux_stats_updater_params.SavePrefs();

  EXPECT_EQ(GetLocalState()->GetString(kLastCheckYMD), kToday);
}

TEST_F(CruxStatsUpdaterTest, IsDailyUpdateNeededLastCheckedTomorrow) {
  GetLocalState()->SetString(kLastCheckYMD, kTomorrow);

  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  EXPECT_EQ(crux_stats_updater_params.GetDailyParam(), "false");
  crux_stats_updater_params.SavePrefs();

  EXPECT_EQ(GetLocalState()->GetString(kLastCheckYMD), kToday);
}

TEST_F(CruxStatsUpdaterTest, IsWeeklyUpdateNeededLastCheckedLastWeek) {
  GetLocalState()->SetInteger(kLastCheckWOY, kLastWeek);

  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  EXPECT_EQ(crux_stats_updater_params.GetWeeklyParam(), "true");
  crux_stats_updater_params.SavePrefs();

  EXPECT_EQ(GetLocalState()->GetInteger(kLastCheckWOY), kThisWeek);
}

TEST_F(CruxStatsUpdaterTest, IsWeeklyUpdateNeededLastCheckedThisWeek) {
  GetLocalState()->SetInteger(kLastCheckWOY, kThisWeek);

  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  EXPECT_EQ(crux_stats_updater_params.GetWeeklyParam(), "false");
  crux_stats_updater_params.SavePrefs();

  EXPECT_EQ(GetLocalState()->GetInteger(kLastCheckWOY), kThisWeek);
}

TEST_F(CruxStatsUpdaterTest, IsWeeklyUpdateNeededLastCheckedNextWeek) {
  GetLocalState()->SetInteger(kLastCheckWOY, kNextWeek);

  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  EXPECT_EQ(crux_stats_updater_params.GetWeeklyParam(), "true");
  crux_stats_updater_params.SavePrefs();

  EXPECT_EQ(GetLocalState()->GetInteger(kLastCheckWOY), kThisWeek);
}

TEST_F(CruxStatsUpdaterTest, IsMonthlyUpdateNeededLastCheckedLastMonth) {
  GetLocalState()->SetInteger(kLastCheckMonth, kLastMonth);

  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  EXPECT_EQ(crux_stats_updater_params.GetMonthlyParam(), "true");
  crux_stats_updater_params.SavePrefs();

  EXPECT_EQ(GetLocalState()->GetInteger(kLastCheckMonth), kThisMonth);
}

TEST_F(CruxStatsUpdaterTest, IsMonthlyUpdateNeededLastCheckedThisMonth) {
  GetLocalState()->SetInteger(kLastCheckMonth, kThisMonth);

  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  EXPECT_EQ(crux_stats_updater_params.GetMonthlyParam(), "false");
  crux_stats_updater_params.SavePrefs();

  EXPECT_EQ(GetLocalState()->GetInteger(kLastCheckMonth), kThisMonth);
}

TEST_F(CruxStatsUpdaterTest, IsMonthlyUpdateNeededLastCheckedNextMonth) {
  GetLocalState()->SetInteger(kLastCheckMonth, kNextMonth);

  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  EXPECT_EQ(crux_stats_updater_params.GetMonthlyParam(), "true");
  crux_stats_updater_params.SavePrefs();

  EXPECT_EQ(GetLocalState()->GetInteger(kLastCheckMonth), kThisMonth);
}

TEST_F(CruxStatsUpdaterTest, HasDateOfInstallationFirstRun) {
  base::Time::Exploded exploded;
  base::Time current_time;

  // Set date to 2018-11-04 (ISO week #44)
  exploded.hour = 0;
  exploded.minute = 0;
  exploded.second = 0;
  exploded.millisecond = 0;
  exploded.day_of_week = 0;
  exploded.year = 2018;
  exploded.month = 11;
  exploded.day_of_month = 4;

  EXPECT_TRUE(base::Time::FromLocalExploded(exploded, &current_time));
  SetCurrentTimeForTest(current_time);

  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  EXPECT_EQ(crux_stats_updater_params.GetDateOfInstallationParam(),
            "2018-11-04");
}

TEST_F(CruxStatsUpdaterTest, HasDailyRetention) {
  base::Time::Exploded exploded;
  base::Time current_time, dtoi_time;

  // Set date to 2018-11-04
  exploded.hour = 0;
  exploded.minute = 0;
  exploded.second = 0;
  exploded.millisecond = 0;
  exploded.day_of_week = 0;
  exploded.year = 2018;
  exploded.month = 11;
  exploded.day_of_month = 4;

  EXPECT_TRUE(base::Time::FromLocalExploded(exploded, &dtoi_time));
  // Make first run date 15 days earlier (still within 30 day window)
  exploded.day_of_month = 20;
  EXPECT_TRUE(base::Time::FromLocalExploded(exploded, &current_time));

  SetCurrentTimeForTest(dtoi_time);
  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  SetCurrentTimeForTest(current_time);
  EXPECT_EQ(crux_stats_updater_params.GetDateOfInstallationParam(),
            "2018-11-04");
}

TEST_F(CruxStatsUpdaterTest, GetUpdateURLHasFirstAndDtoi) {
  base::Time current_time, install_time;

  // Set date to 2018-11-04
  EXPECT_TRUE(base::Time::FromString("2018-11-04", &install_time));

  // Make first run date 15 days earlier (still within 30 day window)
  current_time = install_time + base::Days(16);

  SetCurrentTimeForTest(install_time);
  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  SetCurrentTimeForTest(current_time);

  GURL response = crux_stats_updater_params.GetUpdateURL(
      GURL("https://demo.brave.com"), "platform id here", "channel name here",
      "full crux version here", /*serp_metrics_aggregator=*/nullptr);

  base::StringPairs kv_pairs;
  base::SplitStringIntoKeyValuePairsUsingSubstr(response.query(), '=', "&",
                                                &kv_pairs);
  EXPECT_FALSE(kv_pairs.empty());

  bool first_is_true = false;
  bool has_dtoi = false;
  for (auto& kv : kv_pairs) {
    if (kv.first == "first") {
      EXPECT_EQ(kv.second, "true");
      first_is_true = true;
    } else if (kv.first == "dtoi") {
      EXPECT_EQ(kv.second, "2018-11-04");
      has_dtoi = true;
      // Audit passed-through parameters.
      // Should not be modified (other than url encode).
    } else if (kv.first == "platform") {
      EXPECT_EQ(kv.second, "platform+id+here");
    } else if (kv.first == "channel") {
      EXPECT_EQ(kv.second, "channel+name+here");
    } else if (kv.first == "version") {
      EXPECT_EQ(kv.second, "full+crux+version+here");
    }
  }

  EXPECT_EQ(true, first_is_true);
  EXPECT_EQ(true, has_dtoi);
}

TEST_F(CruxStatsUpdaterTest, HasDailyRetentionExpiration) {
  base::Time::Exploded exploded;
  base::Time current_time, dtoi_time;

  // Set date to 2018-11-04
  exploded.hour = 0;
  exploded.minute = 0;
  exploded.second = 0;
  exploded.millisecond = 0;
  exploded.day_of_week = 0;
  exploded.year = 2018;
  exploded.month = 11;
  exploded.day_of_month = 4;

  EXPECT_TRUE(base::Time::FromLocalExploded(exploded, &dtoi_time));
  // Make first run date a month earlier (outside 30 day window)
  exploded.month = 12;
  EXPECT_TRUE(base::Time::FromLocalExploded(exploded, &current_time));

  SetCurrentTimeForTest(dtoi_time);
  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  SetCurrentTimeForTest(current_time);
  EXPECT_EQ(crux_stats_updater_params.GetDateOfInstallationParam(), "null");
}

// This test ensures that our weekly stats cut over on Monday
TEST_F(CruxStatsUpdaterTest, IsWeeklyUpdateNeededOnMondayLastCheckedOnSunday) {
  base::Time::Exploded exploded;
  base::Time current_time;

  {
    // Set our local state to indicate that the last weekly check was
    // performed during ISO week #43
    GetLocalState()->SetInteger(kLastCheckWOY, 43);

    // Set date to 2018-11-04 (ISO week #44)
    exploded.hour = 0;
    exploded.minute = 0;
    exploded.second = 0;
    exploded.millisecond = 0;
    exploded.day_of_week = 0;
    exploded.year = 2018;
    exploded.month = 11;
    exploded.day_of_month = 4;

    EXPECT_TRUE(base::Time::FromLocalExploded(exploded, &current_time));

    SetCurrentTimeForTest(current_time);
    crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
        GetLocalState());

    // Make sure that the weekly param was set to true, since this is
    // a new ISO week (#44)
    EXPECT_EQ(crux_stats_updater_params.GetWeeklyParam(), "true");
    crux_stats_updater_params.SavePrefs();

    // Make sure that local state was updated to reflect this as well
    EXPECT_EQ(GetLocalState()->GetInteger(kLastCheckWOY), 44);
  }

  {
    // Now it's the next day (Monday)
    exploded.day_of_week = 1;
    exploded.day_of_month = 5;

    EXPECT_TRUE(base::Time::FromLocalExploded(exploded, &current_time));

    SetCurrentTimeForTest(current_time);
    crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
        GetLocalState());

    // Make sure that the weekly param was set to true, since this is
    // a new ISO week (#45)
    EXPECT_EQ(crux_stats_updater_params.GetWeeklyParam(), "true");
    crux_stats_updater_params.SavePrefs();

    // Make sure that local state was updated to reflect this as well
    EXPECT_EQ(GetLocalState()->GetInteger(kLastCheckWOY), 45);
  }

  {
    // Now it's the next day (Tuesday)
    exploded.day_of_week = 2;
    exploded.day_of_month = 6;

    EXPECT_TRUE(base::Time::FromLocalExploded(exploded, &current_time));

    SetCurrentTimeForTest(current_time);
    crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
        GetLocalState());

    // Make sure that the weekly param was set to false, since this is
    // still the same ISO week (#45)
    EXPECT_EQ(crux_stats_updater_params.GetWeeklyParam(), "false");
    crux_stats_updater_params.SavePrefs();

    // Make sure that local state also didn't change
    EXPECT_EQ(GetLocalState()->GetInteger(kLastCheckWOY), 45);
  }
}

TEST_F(CruxStatsUpdaterTest, HasCorrectWeekOfInstallation) {
  base::Time::Exploded exploded;
  base::Time current_time;

  {
    // Set date to 2019-03-24 (Sunday)
    exploded.hour = 0;
    exploded.minute = 0;
    exploded.second = 0;
    exploded.millisecond = 0;
    exploded.day_of_week = 0;
    exploded.year = 2019;
    exploded.month = 3;
    exploded.day_of_month = 24;

    EXPECT_TRUE(base::Time::FromLocalExploded(exploded, &current_time));
    SetCurrentTimeForTest(current_time);

    // Make sure that week of installation is previous Monday
    crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
        GetLocalState());
    EXPECT_EQ(crux_stats_updater_params.GetWeekOfInstallationParam(),
              "2019-03-18");
  }

  {
    // Set date to 2019-03-25 (Monday)
    exploded.hour = 0;
    exploded.minute = 0;
    exploded.second = 0;
    exploded.millisecond = 0;
    exploded.day_of_week = 0;
    exploded.year = 2019;
    exploded.month = 3;
    exploded.day_of_month = 25;

    EXPECT_TRUE(base::Time::FromLocalExploded(exploded, &current_time));
    SetCurrentTimeForTest(current_time);

    // Make sure that week of installation is today, since today is a
    // Monday
    crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
        GetLocalState());
    EXPECT_EQ(crux_stats_updater_params.GetWeekOfInstallationParam(),
              "2019-03-25");
  }

  {
    // Set date to 2019-03-30 (Saturday)
    exploded.hour = 0;
    exploded.minute = 0;
    exploded.second = 0;
    exploded.millisecond = 0;
    exploded.day_of_week = 0;
    exploded.year = 2019;
    exploded.month = 3;
    exploded.day_of_month = 30;

    EXPECT_TRUE(base::Time::FromLocalExploded(exploded, &current_time));
    SetCurrentTimeForTest(current_time);

    // Make sure that week of installation is previous Monday
    crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
        GetLocalState());
    EXPECT_EQ(crux_stats_updater_params.GetWeekOfInstallationParam(),
              "2019-03-25");
  }
}

TEST_F(CruxStatsUpdaterTest, UsagePingRequest) {
  int ping_count = 0;
  GURL last_url;

  crux_stats::CruxStatsUpdater::StatsUpdatedCallback cb = base::BindRepeating(
      [](int* ping_count, GURL* last_url, const GURL& url) {
        *last_url = url;
        (*ping_count)++;
      },
      &ping_count, &last_url);
  SetupStatsUpdater(&cb);

  // daily, monthly, weekly ping
  task_environment_.FastForwardBy(base::Hours(1));
  EXPECT_THAT(last_url.query(),
              HasSubstr("daily=true&weekly=true&monthly=true"));
  EXPECT_THAT(last_url.query(), Not(HasSubstr(crux_stats::kHeadlessRefcode)));

  // daily ping
  task_environment_.AdvanceClock(base::Days(1));
  task_environment_.FastForwardBy(base::Seconds(1));
  EXPECT_THAT(last_url.query(),
              HasSubstr("daily=true&weekly=false&monthly=false"));
  EXPECT_THAT(last_url.query(), Not(HasSubstr(crux_stats::kHeadlessRefcode)));

  // daily, weekly ping
  task_environment_.AdvanceClock(base::Days(7));
  task_environment_.FastForwardBy(base::Seconds(1));
  EXPECT_THAT(last_url.query(),
              HasSubstr("daily=true&weekly=true&monthly=false"));
  EXPECT_THAT(last_url.query(), Not(HasSubstr(crux_stats::kHeadlessRefcode)));

  ASSERT_EQ(ping_count, 3);
}

#if !BUILDFLAG(IS_ANDROID)
TEST_F(CruxStatsUpdaterTest, HeadlessPing) {
  scoped_feature_list_.InitWithFeatures(
      {}, {crux_stats::features::kHeadlessRefcode});
  base::CommandLine::ForCurrentProcess()->AppendSwitch(switches::kHeadless);

  crux_stats::CruxStatsUpdater::StatsUpdatedCallback cb =
      base::BindRepeating([](const GURL& url) { FAIL(); });
  SetupStatsUpdater(&cb);

  // daily, monthly, weekly ping
  task_environment_.FastForwardBy(base::Hours(1));

  crux_stats_updater_ = nullptr;

  scoped_feature_list_.Reset();
  scoped_feature_list_.InitWithFeatures(
      {crux_stats::features::kHeadlessRefcode}, {});

  size_t pings_sent = 0;
  cb = base::BindRepeating(
      [](size_t* pings_sent, const GURL& url) {
        (*pings_sent)++;
        EXPECT_THAT(url.query(), HasSubstr(crux_stats::kHeadlessRefcode));
      },
      &pings_sent);
  SetupStatsUpdater(&cb);

  // daily, monthly, weekly ping
  task_environment_.FastForwardBy(base::Hours(1));
  EXPECT_EQ(pings_sent, 1u);
}
#endif

TEST_F(CruxStatsUpdaterTest, AutomationEnabledPing) {
  scoped_feature_list_.InitWithFeatures(
      {}, {crux_stats::features::kHeadlessRefcode});
  base::CommandLine::ForCurrentProcess()->AppendSwitch(
      switches::kEnableAutomation);

  crux_stats::CruxStatsUpdater::StatsUpdatedCallback cb =
      base::BindRepeating([](const GURL& url) { FAIL(); });
  SetupStatsUpdater(&cb);

  // daily, monthly, weekly ping
  task_environment_.FastForwardBy(base::Hours(1));

  crux_stats_updater_ = nullptr;

  scoped_feature_list_.Reset();
  scoped_feature_list_.InitWithFeatures(
      {crux_stats::features::kHeadlessRefcode}, {});

  size_t pings_sent = 0;
  cb = base::BindRepeating(
      [](size_t* pings_sent, const GURL& url) {
        (*pings_sent)++;

        EXPECT_THAT(url.query(), HasSubstr(crux_stats::kHeadlessRefcode));
      },
      &pings_sent);
  SetupStatsUpdater(&cb);

  // daily, monthly, weekly ping
  task_environment_.FastForwardBy(base::Hours(1));
  EXPECT_EQ(pings_sent, 1u);
}

TEST_F(CruxStatsUpdaterTest, RecordP3APing) {
  crux_stats::CruxStatsUpdater updater(GetLocalState(),
                                         /*profile_manager*/ nullptr);
  updater.SetURLLoaderFactoryForTesting(shared_url_loader_factory_);

  histogram_tester_.ExpectUniqueSample(
      crux_stats::kP3AMonthlyPingHistogramName, 1, 1);
  histogram_tester_.ExpectUniqueSample(crux_stats::kP3ADailyPingHistogramName,
                                       1, 1);

  task_environment_.FastForwardBy(base::Days(1));

  histogram_tester_.ExpectUniqueSample(
      crux_stats::kP3AMonthlyPingHistogramName, 1, 1);
  histogram_tester_.ExpectUniqueSample(crux_stats::kP3ADailyPingHistogramName,
                                       1, 1);
}

TEST_F(CruxStatsUpdaterTest, StatsUpdaterMigration) {
  // Create a pre 1.19 user.
  // Has a download_id, kReferralCheckedForPromoCodeFile is set, has promo code.
  ASSERT_FALSE(GetLocalState()->GetBoolean(kReferralInitialization));
  GetLocalState()->SetString(kReferralDownloadID, "migration");
  GetLocalState()->SetString(kReferralPromoCode, "BRV001");
  GetLocalState()->SetBoolean(kReferralCheckedForPromoCodeFile, true);

  auto params = BuildUpdaterParams();
  GURL base_url("http://localhost:8080");

  // Verify that update url is valid
  const GURL update_url = params->GetUpdateURL(
      base_url, "", "", "", /*serp_metrics_aggregator=*/nullptr);
  EXPECT_TRUE(update_url.is_valid());

  // Verify that daily parameter is true
  std::string query_value;
  EXPECT_TRUE(net::GetValueForKeyInQuery(update_url, "daily", &query_value));
  EXPECT_EQ(query_value, "true");

  // Verify that there is the correct referral code
  EXPECT_TRUE(net::GetValueForKeyInQuery(update_url, "ref", &query_value));
  EXPECT_EQ(query_value, "BRV001");
}

TEST_F(CruxStatsUpdaterTest, UsagePingDisabledFirstCheck) {
  GetLocalState()->SetBoolean(kStatsReportingEnabled, false);

  crux_stats::CruxStatsUpdater::StatsUpdatedCallback cb =
      base::BindRepeating([](const GURL& url) {
        // Dummy URL confirms no request was triggered
        EXPECT_EQ(url.host(), "no-thanks.invalid");
      });
  SetupStatsUpdater(&cb);

  task_environment_.FastForwardBy(base::Hours(1));

  // No prefs should be updated
  EXPECT_FALSE(GetLocalState()->GetBoolean(kFirstCheckMade));
}

TEST_F(CruxStatsUpdaterTest, SendSerpMetricsUsageIfEnabled) {
  ProfileAttributesStorage::RegisterPrefs(GetLocalStateRegistry());
  ProfileAttributesStorage profile_attributes_storage(GetLocalState(),
                                                      base::FilePath());
  serp_metrics::SerpMetricsAllProfilesAggregatorMock
      serp_metrics_aggregator_mock(GetLocalState(), profile_attributes_storage);

  EXPECT_CALL(serp_metrics_aggregator_mock,
              GetSearchCountForYesterday(serp_metrics::SerpMetricType::kCrux,
                                         ::testing::_))
      .WillOnce(::testing::Return(3));

  EXPECT_CALL(serp_metrics_aggregator_mock,
              GetSearchCountForYesterday(serp_metrics::SerpMetricType::kGoogle,
                                         ::testing::_))
      .WillOnce(::testing::Return(2));

  EXPECT_CALL(serp_metrics_aggregator_mock,
              GetSearchCountForYesterday(serp_metrics::SerpMetricType::kOther,
                                         ::testing::_))
      .WillOnce(::testing::Return(1));

  EXPECT_CALL(serp_metrics_aggregator_mock,
              GetSearchCountForStalePeriod(::testing::_))
      .WillOnce(::testing::Return(15));

  auto params = BuildUpdaterParams();
  const GURL update_url = params->GetUpdateURL(
      GURL("http://localhost:8080"),
      /*platform_id=*/"", /*channel_name=*/"", /*full_crux_version=*/"",
      &serp_metrics_aggregator_mock);
  ASSERT_TRUE(update_url.is_valid());

  std::string query_value;

  ASSERT_TRUE(
      net::GetValueForKeyInQuery(update_url, "cruxSearch", &query_value));
  EXPECT_EQ(query_value, "3");

  ASSERT_TRUE(
      net::GetValueForKeyInQuery(update_url, "googleSearch", &query_value));
  EXPECT_EQ(query_value, "2");

  ASSERT_TRUE(
      net::GetValueForKeyInQuery(update_url, "otherSearch", &query_value));
  EXPECT_EQ(query_value, "1");

  ASSERT_TRUE(
      net::GetValueForKeyInQuery(update_url, "staleSearch", &query_value));
  EXPECT_EQ(query_value, "15");
}

TEST_F(CruxStatsUpdaterTest, SavePrefsSetsLastReportedAtToNow) {
  base::Time last_reported_at;
  ASSERT_TRUE(
      base::Time::FromUTCString("2026-04-22T15:30:00", &last_reported_at));
  SetCurrentTimeForTest(last_reported_at);

  crux_stats::CruxStatsUpdaterParams crux_stats_updater_params(
      GetLocalState(), kToday, kThisWeek, kThisMonth);
  crux_stats_updater_params.SavePrefs();

  EXPECT_EQ(GetLocalState()->GetTime(serp_metrics::prefs::kLastReportedAt),
            last_reported_at);
}

TEST_F(CruxStatsUpdaterTest, DoNotSendSerpMetricsUsageIfDisabled) {
  // When `serp_metrics::kSerpMetricsFeature` is disabled, resulting in
  // `serp_metrics` being null, SERP metrics are not reported. In this case, the
  // usage ping must not include any SERP-related metrics.
  auto params = BuildUpdaterParams();

  const GURL update_url = params->GetUpdateURL(
      GURL("http://localhost:8080"),
      /*platform_id=*/"", /*channel_name=*/"", /*full_crux_version=*/"",
      /*serp_metrics_aggregator=*/nullptr);
  ASSERT_TRUE(update_url.is_valid());

  EXPECT_FALSE(net::GetValueForKeyInQuery(update_url, "cruxSearch",
                                          /*out_value=*/nullptr));
  EXPECT_FALSE(net::GetValueForKeyInQuery(update_url, "googleSearch",
                                          /*out_value=*/nullptr));
  EXPECT_FALSE(net::GetValueForKeyInQuery(update_url, "otherSearch",
                                          /*out_value=*/nullptr));
  EXPECT_FALSE(net::GetValueForKeyInQuery(update_url, "staleSearch",
                                          /*out_value=*/nullptr));
}
