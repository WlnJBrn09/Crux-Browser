/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_STATS_CRUX_STATS_UPDATER_PARAMS_H_
#define CRUX_BROWSER_CRUX_STATS_CRUX_STATS_UPDATER_PARAMS_H_

#include <cstdint>
#include <string>
#include <string_view>

#include "base/gtest_prod_util.h"
#include "base/memory/raw_ptr.h"
#include "base/time/time.h"

class CruxStatsUpdaterTest;
class GURL;
class PrefService;

namespace serp_metrics {
class SerpMetricsAllProfilesAggregator;
}  // namespace serp_metrics

namespace crux_stats {

inline constexpr char kHeadlessRefcode[] = "HED001";

bool IsHeadlessOrAutomationMode();

class CruxStatsUpdaterParams {
 public:
  explicit CruxStatsUpdaterParams(PrefService* stats_pref_service);
  CruxStatsUpdaterParams(PrefService* stats_pref_service,
                          const std::string& ymd,
                          int woy,
                          int month);
  CruxStatsUpdaterParams(const CruxStatsUpdaterParams&) = delete;
  CruxStatsUpdaterParams& operator=(const CruxStatsUpdaterParams&) = delete;
  ~CruxStatsUpdaterParams();

  std::string GetDailyParam() const;
  std::string GetWeeklyParam() const;
  std::string GetMonthlyParam() const;
  std::string GetFirstCheckMadeParam() const;
  std::string GetWeekOfInstallationParam() const;
  std::string GetDateOfInstallationParam() const;
  std::string GetReferralCodeParam() const;
  GURL GetUpdateURL(const GURL& base_update_url,
                    std::string_view platform_id,
                    std::string_view channel_name,
                    std::string_view full_crux_version,
                    serp_metrics::SerpMetricsAllProfilesAggregator*
                        serp_metrics_aggregator) const;

  void SavePrefs();

 private:
  friend class ::CruxStatsUpdaterTest;

  raw_ptr<PrefService> stats_pref_service_ = nullptr;
  std::string ymd_;
  int woy_;
  int month_;
  std::string last_check_ymd_;
  int last_check_woy_;
  int last_check_month_;
  bool first_check_made_;
  std::string week_of_installation_;
  base::Time date_of_installation_;
  std::string referral_promo_code_;
  static base::Time g_current_time;
  static bool g_force_first_run;

  void LoadPrefs();

  std::string BooleanToString(bool bool_value) const;

  std::string GetDateAsYMD(const base::Time& time) const;
  std::string GetCurrentDateAsYMD() const;
  std::string GetLastMondayAsYMD() const;
  int GetCurrentMonth() const;
  int GetCurrentISOWeekNumber() const;

  // Returns the current time, allows override from tests
  base::Time GetCurrentTimeNow() const;

  // Gets the previous day, since that is the most recent time another stats
  // ping could have fired.
  base::Time GetReferenceTime() const;

  bool ShouldForceFirstRun() const;

  static void SetCurrentTimeForTest(const base::Time& current_time);
  static void SetFirstRunForTest(bool first_run);
};

}  // namespace crux_stats

#endif  // CRUX_BROWSER_CRUX_STATS_CRUX_STATS_UPDATER_PARAMS_H_
