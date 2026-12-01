// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_NEWS_BROWSER_CRUX_NEWS_P3A_H_
#define CRUX_COMPONENTS_CRUX_NEWS_BROWSER_CRUX_NEWS_P3A_H_

#include "base/containers/flat_map.h"
#include "base/memory/raw_ptr.h"
#include "base/scoped_observation.h"
#include "base/timer/wall_clock_timer.h"
#include "crux/components/crux_news/browser/crux_news_pref_manager.h"

class PrefService;

namespace crux_news::p3a {

enum class ActionType { kCardView, kCardVisit, kSidebarFilterUsage };

enum class SubscribeType { kChannels, kPublishers };

inline constexpr char kWeeklySessionCountHistogramName[] =
    "Crux.Today.WeeklySessionCount";
inline constexpr char kTotalCardViewsHistogramName[] =
    "Crux.Today.WeeklyTotalCardViews";
inline constexpr char kDirectFeedsTotalHistogramName[] =
    "Crux.Today.DirectFeedsTotal.3";
inline constexpr char kWeeklyAddedDirectFeedsHistogramName[] =
    "Crux.Today.WeeklyAddedDirectFeedsCount";
inline constexpr char kLastUsageTimeHistogramName[] =
    "Crux.Today.LastUsageTime";
inline constexpr char kNewUserReturningHistogramName[] =
    "Crux.Today.NewUserReturning";
inline constexpr char kTotalCardClicksHistogramName[] =
    "Crux.Today.WeeklyTotalCardClicks";
inline constexpr char kSidebarFilterUsageHistogramName[] =
    "Crux.Today.SidebarFilterUsages";
inline constexpr char kClickCardDepthHistogramName[] =
    "Crux.Today.ClickCardDepth";
inline constexpr char kChannelCountHistogramName[] =
    "Crux.Today.ChannelCount.2";
inline constexpr char kPublisherCountHistogramName[] =
    "Crux.Today.PublisherCount.2";
inline constexpr char kIsEnabledHistogramName[] = "Crux.Today.IsEnabled";
inline constexpr char kEnabledSettingHistogramName[] =
    "Crux.Today.EnabledSetting";
inline constexpr char kUsageMonthlyHistogramName[] = "Crux.Today.UsageMonthly";
inline constexpr char kUsageDailyHistogramName[] = "Crux.Today.UsageDaily";

class NewsMetrics : public CruxNewsPrefManager::PrefObserver {
 public:
  NewsMetrics(PrefService* prefs, CruxNewsPrefManager& pref_manager);
  ~NewsMetrics() override;

  NewsMetrics(const NewsMetrics&) = delete;
  NewsMetrics& operator=(const NewsMetrics&) = delete;

  void RecordAtInit();
  void RecordAtSessionStart();

  void RecordTotalActionCount(ActionType action, uint64_t count_delta);
  void RecordVisitCardDepth(uint32_t new_visit_card_depth);

  // CruxNewsPrefManager::PrefObserver:
  void OnConfigChanged() override;
  void OnPublishersChanged() override;
  void OnChannelsChanged() override;

 private:
  // These are managed internally, by observing prefs.
  void RecordFeatureEnabledChange();
  void RecordTotalSubscribedCount(SubscribeType subscribe_type,
                                  std::optional<size_t> total);
  void RecordDirectFeedsTotal();
  void RecordWeeklyAddedDirectFeedsCount(int change);

  uint64_t AddToWeeklyStorageAndGetSum(const char* pref_name, int change);
  bool IsMonthlyActiveUser();
  void RecordLastUsageTime();
  void RecordNewUserReturning();
  void RecordWeeklySessionCount(bool is_add);

  raw_ptr<PrefService> prefs_;
  raw_ref<CruxNewsPrefManager> pref_manager_;
  bool was_enabled_ = false;
  uint32_t direct_feed_count_ = 0;

  base::WallClockTimer report_timer_;
  base::flat_map<SubscribeType, size_t> subscription_counts_;

  base::ScopedObservation<CruxNewsPrefManager,
                          CruxNewsPrefManager::PrefObserver>
      observation_{this};
};

}  // namespace crux_news::p3a

#endif  // CRUX_COMPONENTS_CRUX_NEWS_BROWSER_CRUX_NEWS_P3A_H_
