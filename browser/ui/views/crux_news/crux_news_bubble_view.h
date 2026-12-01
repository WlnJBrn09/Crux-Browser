// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_BUBBLE_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_BUBBLE_VIEW_H_

#include "base/memory/raw_ptr.h"
#include "content/public/browser/web_contents.h"
#include "ui/base/metadata/metadata_header_macros.h"
#include "ui/gfx/geometry/size.h"
#include "ui/views/bubble/bubble_dialog_delegate_view.h"
#include "ui/views/controls/label.h"
#include "ui/views/view.h"
#include "ui/views/widget/widget.h"

class CruxNewsFeedsContainerView;
namespace crux_news {
class CruxNewsBubbleController;
}

class CruxNewsBubbleView : public views::BubbleDialogDelegateView {
  METADATA_HEADER(CruxNewsBubbleView, views::BubbleDialogDelegateView)
 public:
  static base::WeakPtr<views::Widget> Show(views::View* anchor,
                                           content::WebContents* contents);

  explicit CruxNewsBubbleView(views::View* action_view,
                               content::WebContents* contents);
  CruxNewsBubbleView(const CruxNewsBubbleView&) = delete;
  CruxNewsBubbleView& operator=(const CruxNewsBubbleView&) = delete;
  ~CruxNewsBubbleView() override;

  void OpenManageFeeds();

  // views::BubbleDialogDelegateView:
  void OnWidgetDestroyed(views::Widget*) override;

 private:
  raw_ptr<content::WebContents> contents_ = nullptr;
  raw_ptr<views::Label> title_label_ = nullptr;
  raw_ptr<views::Label> subtitle_label_ = nullptr;
  raw_ptr<CruxNewsFeedsContainerView> feeds_container_ = nullptr;

  base::WeakPtr<crux_news::CruxNewsBubbleController> controller_;
};

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_BUBBLE_VIEW_H_
