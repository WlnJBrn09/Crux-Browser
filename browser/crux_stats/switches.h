// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_CRUX_STATS_SWITCHES_H_
#define CRUX_BROWSER_CRUX_STATS_SWITCHES_H_

namespace crux_stats {

namespace switches {

// Allows setting the usage server to a custom host. Useful both for manual
// testing against staging and for browser tests.
inline constexpr char kCruxStatsUpdaterServer[] = "crux-stats-updater-server";

}  // namespace switches
}  // namespace crux_stats

#endif  // CRUX_BROWSER_CRUX_STATS_SWITCHES_H_
