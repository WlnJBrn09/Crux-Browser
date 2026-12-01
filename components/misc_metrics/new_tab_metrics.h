// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_MISC_METRICS_NEW_TAB_METRICS_H_
#define CRUX_COMPONENTS_MISC_METRICS_NEW_TAB_METRICS_H_

#include "base/timer/wall_clock_timer.h"
#include "crux/components/crux_new_tab_ui/crux_new_tab_page.mojom.h"
#include "crux/components/time_period_storage/weekly_storage.h"
#include "mojo/public/cpp/bindings/receiver_set.h"

class PrefRegistrySimple;
class PrefService;

namespace misc_metrics {

inline constexpr char kNTPSearchEngineHistogramName[] =
    "Crux.Search.WidgetDefault";
inline constexpr char kNTPSearchUsageHistogramName[] =
    "Crux.Search.WidgetUsage";
inline constexpr char kNTPGoogleWidgetUsageHistogramName[] =
    "Crux.Search.GoogleWidgetUsage";

class NewTabMetrics : public crux_new_tab_page::mojom::NewTabMetrics {
 public:
  explicit NewTabMetrics(PrefService* local_state);
  ~NewTabMetrics() override;

  NewTabMetrics(const NewTabMetrics&) = delete;
  NewTabMetrics& operator=(const NewTabMetrics&) = delete;

  static void RegisterPrefs(PrefRegistrySimple* registry);

  void Bind(
      mojo::PendingReceiver<crux_new_tab_page::mojom::NewTabMetrics> receiver);

  // crux_new_tab_page::mojom::NewTabMetrics:
  void ReportNTPSearchDefaultEngine(
      std::optional<int64_t> prepopulate_id) override;
  void ReportNTPSearchUsage(int64_t prepopulate_id) override;

 private:
  void ReportCounts();

  mojo::ReceiverSet<crux_new_tab_page::mojom::NewTabMetrics> receivers_;

  WeeklyStorage usage_storage_;

  base::WallClockTimer update_timer_;
};

}  // namespace misc_metrics

#endif  // CRUX_COMPONENTS_MISC_METRICS_NEW_TAB_METRICS_H_
