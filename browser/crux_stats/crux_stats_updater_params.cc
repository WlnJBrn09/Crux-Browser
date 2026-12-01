/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_stats/crux_stats_updater_params.h"

#include <cmath>
#include <optional>

#include "base/command_line.h"
#include "base/logging.h"
#include "base/strings/string_number_conversions.h"
#include "base/strings/string_util.h"
#include "base/time/time.h"
#include "crux/browser/crux_stats/features.h"
#include "crux/browser/crux_stats/first_run_util.h"
#include "crux/browser/serp_metrics/serp_metrics_all_profiles_aggregator.h"
#include "crux/components/crux_referrals/common/pref_names.h"
#include "crux/components/crux_stats/browser/crux_stats_updater_util.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/serp_metrics/pref_names.h"
#include "crux/components/serp_metrics/serp_metric_type.h"
#include "build/build_config.h"
#include "chrome/browser/headless/headless_mode_util.h"
#include "components/prefs/pref_service.h"
#include "content/public/common/content_switches.h"
#include "net/base/url_util.h"
#include "url/gurl.h"

namespace crux_stats {

base::Time CruxStatsUpdaterParams::g_current_time;
bool CruxStatsUpdaterParams::g_force_first_run = false;
static constexpr base::TimeDelta g_dtoi_delete_delta =
    base::Seconds(30 * 24 * 60 * 60);

bool IsHeadlessOrAutomationMode() {
  return headless::IsHeadlessMode() ||
         base::CommandLine::ForCurrentProcess()->HasSwitch(
             ::switches::kEnableAutomation);
}

CruxStatsUpdaterParams::CruxStatsUpdaterParams(
    PrefService* stats_pref_service)
    : CruxStatsUpdaterParams(stats_pref_service,
                              GetCurrentDateAsYMD(),
                              GetCurrentISOWeekNumber(),
                              GetCurrentMonth()) {}

CruxStatsUpdaterParams::CruxStatsUpdaterParams(
    PrefService* stats_pref_service,
    const std::string& ymd,
    int woy,
    int month)
    : stats_pref_service_(stats_pref_service),
      ymd_(ymd),
      woy_(woy),
      month_(month) {
  LoadPrefs();
}

CruxStatsUpdaterParams::~CruxStatsUpdaterParams() = default;

std::string CruxStatsUpdaterParams::GetDailyParam() const {
  return BooleanToString(
      base::CompareCaseInsensitiveASCII(ymd_, last_check_ymd_) == 1);
}

std::string CruxStatsUpdaterParams::GetWeeklyParam() const {
  return BooleanToString(last_check_woy_ == 0 || woy_ != last_check_woy_);
}

std::string CruxStatsUpdaterParams::GetMonthlyParam() const {
  return BooleanToString(last_check_month_ == 0 || month_ != last_check_month_);
}

std::string CruxStatsUpdaterParams::GetFirstCheckMadeParam() const {
  return BooleanToString(!first_check_made_);
}

std::string CruxStatsUpdaterParams::GetWeekOfInstallationParam() const {
  return week_of_installation_;
}

std::string CruxStatsUpdaterParams::GetDateOfInstallationParam() const {
  return (GetCurrentTimeNow() - date_of_installation_ >= g_dtoi_delete_delta)
             ? "null"
             : crux_stats::GetDateAsYMD(date_of_installation_);
}

std::string CruxStatsUpdaterParams::GetReferralCodeParam() const {
  if (IsHeadlessOrAutomationMode() &&
      features::IsHeadlessClientRefcodeEnabled()) {
    return kHeadlessRefcode;
  }
  return referral_promo_code_.empty() ? "none" : referral_promo_code_;
}

void CruxStatsUpdaterParams::LoadPrefs() {
  last_check_ymd_ = stats_pref_service_->GetString(kLastCheckYMD);
  last_check_woy_ = stats_pref_service_->GetInteger(kLastCheckWOY);
  last_check_month_ = stats_pref_service_->GetInteger(kLastCheckMonth);
  first_check_made_ = stats_pref_service_->GetBoolean(kFirstCheckMade);
  week_of_installation_ = stats_pref_service_->GetString(kWeekOfInstallation);
  if (week_of_installation_.empty())
    week_of_installation_ = GetLastMondayAsYMD();

  if (ShouldForceFirstRun()) {
    date_of_installation_ = GetCurrentTimeNow();
  } else {
    date_of_installation_ = GetFirstRunTime(stats_pref_service_);
    if (date_of_installation_.is_null()) {
      LOG(WARNING)
          << "Couldn't find the time of first run. This should only happen "
             "when running tests, but never in production code.";
    }
  }

  referral_promo_code_ = stats_pref_service_->GetString(kReferralPromoCode);
}

void CruxStatsUpdaterParams::SavePrefs() {
  stats_pref_service_->SetString(kLastCheckYMD, ymd_);
  stats_pref_service_->SetInteger(kLastCheckWOY, woy_);
  stats_pref_service_->SetInteger(kLastCheckMonth, month_);
  stats_pref_service_->SetBoolean(kFirstCheckMade, true);
  stats_pref_service_->SetString(kWeekOfInstallation, week_of_installation_);
  // `kLastReportedAt` records the time of the last successful ping; this
  // method is only reached after a confirmed 2xx server response.
  stats_pref_service_->SetTime(serp_metrics::prefs::kLastReportedAt,
                               GetCurrentTimeNow());
}

std::string CruxStatsUpdaterParams::BooleanToString(bool bool_value) const {
  return bool_value ? "true" : "false";
}

std::string CruxStatsUpdaterParams::GetCurrentDateAsYMD() const {
  return crux_stats::GetDateAsYMD(GetCurrentTimeNow());
}

std::string CruxStatsUpdaterParams::GetLastMondayAsYMD() const {
  base::Time now = GetCurrentTimeNow();
  base::Time last_monday = GetLastMondayTime(now);

  return crux_stats::GetDateAsYMD(last_monday);
}

int CruxStatsUpdaterParams::GetCurrentMonth() const {
  base::Time now = GetCurrentTimeNow();
  base::Time::Exploded exploded;
  now.LocalExplode(&exploded);
  return exploded.month;
}

int CruxStatsUpdaterParams::GetCurrentISOWeekNumber() const {
  return GetIsoWeekNumber(GetCurrentTimeNow());
}

base::Time CruxStatsUpdaterParams::GetReferenceTime() const {
  return GetCurrentTimeNow() - base::Days(1);
}

base::Time CruxStatsUpdaterParams::GetCurrentTimeNow() const {
  return g_current_time.is_null() ? base::Time::Now() : g_current_time;
}

GURL CruxStatsUpdaterParams::GetUpdateURL(
    const GURL& base_update_url,
    std::string_view platform_id,
    std::string_view channel_name,
    std::string_view full_crux_version,
    serp_metrics::SerpMetricsAllProfilesAggregator* serp_metrics_aggregator)
    const {
  GURL update_url(base_update_url);
  update_url = net::AppendQueryParameter(update_url, "platform", platform_id);
  update_url = net::AppendQueryParameter(update_url, "channel", channel_name);
  update_url =
      net::AppendQueryParameter(update_url, "version", full_crux_version);
  update_url = net::AppendQueryParameter(update_url, "daily", GetDailyParam());
  update_url =
      net::AppendQueryParameter(update_url, "weekly", GetWeeklyParam());
  update_url =
      net::AppendQueryParameter(update_url, "monthly", GetMonthlyParam());
  update_url =
      net::AppendQueryParameter(update_url, "first", GetFirstCheckMadeParam());
  update_url = net::AppendQueryParameter(update_url, "woi",
                                         GetWeekOfInstallationParam());
  update_url = net::AppendQueryParameter(update_url, "dtoi",
                                         GetDateOfInstallationParam());
  update_url =
      net::AppendQueryParameter(update_url, "ref", GetReferralCodeParam());
  if (serp_metrics_aggregator && ymd_ != last_check_ymd_) {
    // If `kSerpMetricsFeature` is disabled, `serp_metrics_aggregator` will be
    // null and SERP metrics will not be reported.

    update_url = net::AppendQueryParameter(
        update_url, "cruxSearch",
        base::NumberToString(
            serp_metrics_aggregator->GetSearchCountForYesterday(
                serp_metrics::SerpMetricType::kCrux,
                /*last_reported_at=*/std::nullopt)));

    update_url = net::AppendQueryParameter(
        update_url, "googleSearch",
        base::NumberToString(
            serp_metrics_aggregator->GetSearchCountForYesterday(
                serp_metrics::SerpMetricType::kGoogle,
                /*last_reported_at=*/std::nullopt)));

    update_url = net::AppendQueryParameter(
        update_url, "otherSearch",
        base::NumberToString(
            serp_metrics_aggregator->GetSearchCountForYesterday(
                serp_metrics::SerpMetricType::kOther,
                /*last_reported_at=*/std::nullopt)));

    update_url = net::AppendQueryParameter(
        update_url, "staleSearch",
        base::NumberToString(
            serp_metrics_aggregator->GetSearchCountForStalePeriod(
                /*last_reported_at=*/std::nullopt)));
  }

  return update_url;
}

// static
bool CruxStatsUpdaterParams::ShouldForceFirstRun() const {
  return g_force_first_run;
}

// static
void CruxStatsUpdaterParams::SetCurrentTimeForTest(
    const base::Time& current_time) {
  g_current_time = current_time;
}

// static
void CruxStatsUpdaterParams::SetFirstRunForTest(bool first_run) {
  g_force_first_run = first_run;
}

}  // namespace crux_stats
