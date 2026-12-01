// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_FEED_ITEM_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_FEED_ITEM_VIEW_H_

#include <vector>

#include "crux/browser/crux_news/crux_news_tab_helper.h"
#include "ui/views/controls/label.h"
#include "ui/views/view.h"

namespace content {
class WebContents;
}

namespace views {
class MdTextButton;
}

class CruxNewsFeedItemView : public views::View,
                              public CruxNewsTabHelper::PageFeedsObserver {
  METADATA_HEADER(CruxNewsFeedItemView, views::View)
 public:

  CruxNewsFeedItemView(const GURL& feed_url, content::WebContents* contents);
  CruxNewsFeedItemView(const CruxNewsFeedItemView&) = delete;
  CruxNewsFeedItemView& operator=(const CruxNewsFeedItemView&) = delete;
  ~CruxNewsFeedItemView() override;

  void Update();
  void OnPressed();

  // CruxNewsTabHelper::PageFeedsObserver:
  void OnAvailableFeedsChanged(const std::vector<GURL>& feed_urls) override;

 private:
  bool loading_ = false;
  raw_ptr<views::Label> title_ = nullptr;
  raw_ptr<views::MdTextButton> subscribe_button_ = nullptr;

  GURL feed_url_;
  raw_ptr<content::WebContents> contents_;
  raw_ptr<CruxNewsTabHelper> tab_helper_;

  base::ScopedObservation<CruxNewsTabHelper,
                          CruxNewsTabHelper::PageFeedsObserver>
      tab_helper_observation_{this};
};

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_FEED_ITEM_VIEW_H_
