/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/frame/crux_contents_view_util.h"

#include "crux/browser/ui/views/frame/crux_browser_view.h"
#include "chrome/browser/ui/layout_constants.h"

// static
int CruxContentsViewUtil::GetRoundedCornersWebViewMargin(
    const BrowserWindowInterface* browser) {
  return CruxBrowserView::ShouldUseCruxWebViewRoundedCornersForContents(
             browser)
             ? kRoundedCornersContentsViewMargin
             : 0;
}
