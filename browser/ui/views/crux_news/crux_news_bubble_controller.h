/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_BUBBLE_CONTROLLER_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_BUBBLE_CONTROLLER_H_

#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "content/public/browser/web_contents_user_data.h"

namespace content {
class WebContents;
}

namespace views {
class View;
}

class CruxNewsBubbleView;

namespace crux_news {

class CruxNewsBubbleController
    : public content::WebContentsUserData<CruxNewsBubbleController> {
 public:
  static CruxNewsBubbleController* CreateOrGetFromWebContents(
      content::WebContents* web_contents);

  ~CruxNewsBubbleController() override;

  void ShowBubble(views::View* anchor_view);
  CruxNewsBubbleView* GetBubble();
  void OnBubbleClosed();
  base::WeakPtr<CruxNewsBubbleController> AsWeakPtr();

 private:
  friend class content::WebContentsUserData<CruxNewsBubbleController>;
  WEB_CONTENTS_USER_DATA_KEY_DECL();

  explicit CruxNewsBubbleController(content::WebContents* web_contents);

  raw_ptr<CruxNewsBubbleView> bubble_ = nullptr;
  raw_ptr<content::WebContents> web_contents_ = nullptr;

  base::WeakPtrFactory<CruxNewsBubbleController> weak_ptr_factory_{this};
};

}  // namespace crux_news

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_NEWS_CRUX_NEWS_BUBBLE_CONTROLLER_H_
