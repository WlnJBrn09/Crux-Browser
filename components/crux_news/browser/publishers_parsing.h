// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_NEWS_BROWSER_PUBLISHERS_PARSING_H_
#define CRUX_COMPONENTS_CRUX_NEWS_BROWSER_PUBLISHERS_PARSING_H_

#include <optional>
#include <vector>

#include "crux/components/crux_news/browser/crux_news_pref_manager.h"
#include "crux/components/crux_news/common/crux_news.mojom-forward.h"
#include "crux/components/crux_news/common/locales_helper.h"

namespace base {
class Value;
}  // namespace base

namespace crux_news {

std::optional<Publishers> ParseCombinedPublisherList(const base::Value& value);

void ParseDirectPublisherList(const std::vector<DirectFeed>& direct_feeds,
                              std::vector<mojom::PublisherPtr>* publishers);

}  // namespace crux_news

#endif  // CRUX_COMPONENTS_CRUX_NEWS_BROWSER_PUBLISHERS_PARSING_H_
