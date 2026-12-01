/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_STATS_BROWSER_CRUX_STATS_UPDATER_UTIL_H_
#define CRUX_COMPONENTS_CRUX_STATS_BROWSER_CRUX_STATS_UPDATER_UTIL_H_

#include <optional>
#include <string>
#include <string_view>

#include "base/time/time.h"

class PrefService;

namespace crux_stats {

std::string GetDateAsYMD(const base::Time& time, bool use_utc = false);

// Returns platform with architecture information i.e. winx64-bc, osxarm64-bc
std::string GetPlatformIdentifier();

// Returns platform without architecture information i.e. windows, macos
std::string GetGeneralPlatformIdentifier();

int GetIsoWeekNumber(const base::Time& time);

base::Time GetLastMondayTime(const base::Time& time);

std::optional<base::Time> GetYMDAsDate(std::string_view ymd,
                                       bool use_utc = false);

std::string GetAPIKey();

enum : uint8_t {
  kIsInactiveUser = 0,
  kIsDailyUser = (1 << 0),
  kIsWeeklyUser = (1 << 1),
  kIsMonthlyUser = (1 << 2),
};

uint8_t UsageBitfieldFromTimestamp(const base::Time& last_usage_time,
                                   const base::Time& last_reported_usage_time);

}  // namespace crux_stats

#endif  // CRUX_COMPONENTS_CRUX_STATS_BROWSER_CRUX_STATS_UPDATER_UTIL_H_
