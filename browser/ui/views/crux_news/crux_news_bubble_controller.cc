/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/crux_news/crux_news_bubble_controller.h"

#include <vector>

#include "base/check.h"
#include "base/memory/ptr_util.h"
#include "crux/browser/ui/views/crux_news/crux_news_bubble_view.h"
#include "ui/views/bubble/bubble_dialog_delegate_view.h"
#include "ui/views/view.h"

namespace crux_news {
// static
CruxNewsBubbleController*
CruxNewsBubbleController::CreateOrGetFromWebContents(
    content::WebContents* web_contents) {
  CHECK(web_contents);
  CruxNewsBubbleController::CreateForWebContents(web_contents);
  return CruxNewsBubbleController::FromWebContents(web_contents);
}

CruxNewsBubbleController::~CruxNewsBubbleController() = default;

void CruxNewsBubbleController::ShowBubble(views::View* anchor_view) {
  if (!anchor_view) {
    return;
  }

  bubble_ = new CruxNewsBubbleView(anchor_view, web_contents_);
  views::BubbleDialogDelegateView::CreateBubble(
      base::WrapUnique(
          static_cast<views::BubbleDialogDelegateView*>(bubble_.get())))
      ->Show();
}

CruxNewsBubbleView* CruxNewsBubbleController::GetBubble() {
  return bubble_;
}

void CruxNewsBubbleController::OnBubbleClosed() {
  bubble_ = nullptr;
}

base::WeakPtr<CruxNewsBubbleController>
CruxNewsBubbleController::AsWeakPtr() {
  return weak_ptr_factory_.GetWeakPtr();
}

CruxNewsBubbleController::CruxNewsBubbleController(
    content::WebContents* web_contents)
    : content::WebContentsUserData<CruxNewsBubbleController>(*web_contents),
      web_contents_(web_contents) {}

WEB_CONTENTS_USER_DATA_KEY_IMPL(CruxNewsBubbleController);

}  // namespace crux_news
