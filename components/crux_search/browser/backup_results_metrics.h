/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_BACKUP_RESULTS_METRICS_H_
#define CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_BACKUP_RESULTS_METRICS_H_

#include "base/memory/raw_ptr.h"
#include "base/timer/wall_clock_timer.h"

class PrefRegistrySimple;
class PrefService;

namespace crux_search {

inline constexpr char kBackupResultsFailuresHistogramName[] =
    "Crux.Search.BackupResultsFailures.2";

// Metrics for tracking background search query failures
// Only reports if at least one background search query was made in the
// past 24 hour reporting frame.
class BackupResultsMetrics {
 public:
  explicit BackupResultsMetrics(PrefService* local_state);
  ~BackupResultsMetrics();

  BackupResultsMetrics(const BackupResultsMetrics&) = delete;
  BackupResultsMetrics& operator=(const BackupResultsMetrics&) = delete;

  static void RegisterPrefs(PrefRegistrySimple* registry);
  static void RegisterLocalStatePrefsForMigration(PrefRegistrySimple* registry);
  static void MigrateObsoleteLocalStatePrefs(PrefService* local_state);

  // Called when a background search query is made
  // |is_failure| - true if the query failed, false if it succeeded or started
  void RecordQuery(bool is_failure);

 private:
  void ReportMetrics();

  raw_ptr<PrefService> local_state_;

  base::WallClockTimer report_timer_;
};

}  // namespace crux_search

#endif  // CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_BACKUP_RESULTS_METRICS_H_
