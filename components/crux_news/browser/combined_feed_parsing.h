// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_NEWS_BROWSER_COMBINED_FEED_PARSING_H_
#define CRUX_COMPONENTS_CRUX_NEWS_BROWSER_COMBINED_FEED_PARSING_H_

#include <vector>

#include "crux/components/crux_news/common/crux_news.mojom.h"

namespace base {
class Value;
}  // namespace base

namespace crux_news {

// Convert from the "combined feed" hosted remotely to Crux News mojom items.
std::vector<mojom::FeedItemPtr> ParseFeedItems(const base::Value& value);

}  // namespace crux_news

#endif  // CRUX_COMPONENTS_CRUX_NEWS_BROWSER_COMBINED_FEED_PARSING_H_
