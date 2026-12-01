/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/search_engine/search_engine_util.h"

#include <optional>

#include "crux/components/crux_ads/core/internal/common/search_engine/search_engine_constants.h"
#include "crux/components/crux_ads/core/internal/common/search_engine/search_engine_info.h"
#include "third_party/re2/src/re2/re2.h"
#include "url/gurl.h"

namespace crux_ads {

namespace {

std::optional<SearchEngineInfo> FindSearchEngine(const GURL& url) {
  if (!url.is_valid()) {
    return std::nullopt;
  }

  const GURL url_with_empty_path = url.GetWithEmptyPath();

  for (const auto& search_engine : GetSearchEngines()) {
    if (RE2::FullMatch(url_with_empty_path.spec(), search_engine.url_pattern) ||
        RE2::FullMatch(url.spec(), search_engine.url_pattern)) {
      return search_engine;
    }
  }

  return std::nullopt;
}

}  // namespace

bool IsSearchEngine(const GURL& url) {
  return !!FindSearchEngine(url);
}

}  // namespace crux_ads
