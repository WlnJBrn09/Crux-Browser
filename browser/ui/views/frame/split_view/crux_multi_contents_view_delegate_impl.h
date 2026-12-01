/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_FRAME_SPLIT_VIEW_CRUX_MULTI_CONTENTS_VIEW_DELEGATE_IMPL_H_
#define CRUX_BROWSER_UI_VIEWS_FRAME_SPLIT_VIEW_CRUX_MULTI_CONTENTS_VIEW_DELEGATE_IMPL_H_

#include "chrome/browser/ui/views/frame/multi_contents_view_delegate.h"

class BrowserWindowInterface;

class CruxMultiContentsViewDelegateImpl
    : public MultiContentsViewDelegateImpl {
 public:
  explicit CruxMultiContentsViewDelegateImpl(BrowserWindowInterface& browser);
  ~CruxMultiContentsViewDelegateImpl() override;

  // MultiContentsViewDelegateImpl:
  void WebContentsFocused(content::WebContents* contents) override;
  void ResizeWebContents(double ratio, bool done_resizing) override;

 private:
  const raw_ref<BrowserWindowInterface> bwi_;
};

#endif  // CRUX_BROWSER_UI_VIEWS_FRAME_SPLIT_VIEW_CRUX_MULTI_CONTENTS_VIEW_DELEGATE_IMPL_H_
