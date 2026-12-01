// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_PERF_CRUX_PERF_SWITCHES_H_
#define CRUX_BROWSER_PERF_CRUX_PERF_SWITCHES_H_

namespace perf::switches {

// All switches in alphabetical order.

// Enables some Crux's widely used features for a testing profile in perf
// tests. --user-data-dir should be set.
inline constexpr char kEnableCruxFeaturesForPerfTesting[] =
    "enable-crux-features-for-perf-testing";

}  // namespace perf::switches

#endif  // CRUX_BROWSER_PERF_CRUX_PERF_SWITCHES_H_
