/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_STATS_BROWSER_CRUX_STATS_UPDATER_OBSERVER_H_
#define CRUX_COMPONENTS_CRUX_STATS_BROWSER_CRUX_STATS_UPDATER_OBSERVER_H_

#include "base/observer_list_types.h"

namespace crux_stats {

class CruxStatsUpdaterObserver : public base::CheckedObserver {
 public:
  ~CruxStatsUpdaterObserver() override {}

  virtual void OnStatsPingFired() {}
};

}  // namespace crux_stats
#endif  // CRUX_COMPONENTS_CRUX_STATS_BROWSER_CRUX_STATS_UPDATER_OBSERVER_H_
