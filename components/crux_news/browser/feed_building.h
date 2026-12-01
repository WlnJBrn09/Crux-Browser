// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_NEWS_BROWSER_FEED_BUILDING_H_
#define CRUX_COMPONENTS_CRUX_NEWS_BROWSER_FEED_BUILDING_H_

#include <string>
#include <vector>

#include "base/containers/flat_map.h"
#include "crux/components/crux_news/browser/crux_news_pref_manager.h"
#include "crux/components/crux_news/browser/channels_controller.h"
#include "crux/components/crux_news/browser/publishers_parsing.h"
#include "crux/components/crux_news/common/crux_news.mojom-forward.h"
#include "crux/components/crux_news/common/crux_news.mojom.h"
#include "components/prefs/pref_service.h"
#include "third_party/abseil-cpp/absl/container/flat_hash_set.h"

namespace crux_news {

bool BuildFeed(const std::vector<mojom::FeedItemPtr>& feed_items,
               const absl::flat_hash_set<std::string>& history_hosts,
               const Publishers* publishers,
               mojom::Feed* feed,
               const SubscriptionsSnapshot& subscriptions);

// Exposed for testing
bool ShouldDisplayFeedItem(const mojom::FeedItemPtr& feed_item,
                           const Publishers* publishers,
                           const Channels& channels);

}  // namespace crux_news

#endif  // CRUX_COMPONENTS_CRUX_NEWS_BROWSER_FEED_BUILDING_H_
