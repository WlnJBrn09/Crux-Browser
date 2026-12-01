// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_FEEDS_CONTAINER_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_FEEDS_CONTAINER_VIEW_H_

#include <vector>

#include "ui/base/metadata/metadata_header_macros.h"
#include "ui/gfx/geometry/size.h"
#include "ui/views/layout/layout_types.h"
#include "ui/views/view.h"
#include "url/gurl.h"

namespace content {
class WebContents;
}

class CruxNewsFeedsContainerView : public views::View {
  METADATA_HEADER(CruxNewsFeedsContainerView, views::View)
 public:
  CruxNewsFeedsContainerView(const std::vector<GURL>& available_feeds,
                              content::WebContents* contents);
  CruxNewsFeedsContainerView(const CruxNewsFeedsContainerView&) = delete;
  CruxNewsFeedsContainerView& operator=(const CruxNewsFeedsContainerView&) =
      delete;
  ~CruxNewsFeedsContainerView() override;
};

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_FEEDS_CONTAINER_VIEW_H_
