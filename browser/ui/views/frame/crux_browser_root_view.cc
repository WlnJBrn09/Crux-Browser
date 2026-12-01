/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/frame/crux_browser_root_view.h"

#include "crux/browser/ui/tabs/public/vertical_tab_controller.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/tabs/features.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "ui/base/metadata/metadata_impl_macros.h"

CruxBrowserRootView::CruxBrowserRootView(BrowserView* browser_view,
                                           views::Widget* widget)
    : BrowserRootView(browser_view, widget), browser_(browser_view->browser()) {
  if (!browser_->GetProfile()->IsRegularProfile()) {
    theme_observation_.Observe(ui::NativeTheme::GetInstanceForNativeUi());
  }
}

CruxBrowserRootView::~CruxBrowserRootView() = default;

bool CruxBrowserRootView::OnMouseWheel(const ui::MouseWheelEvent& event) {
  // Bypass BrowserRootView::OnMouseWheel() to avoid tab cycling feature.
#if BUILDFLAG(IS_LINUX)
  if (!base::FeatureList::IsEnabled(tabs::kCruxChangeActiveTabOnScrollEvent)) {
    return RootView::OnMouseWheel(event);
  }
#endif

  // As vertical tabs are always in a scroll view, we should prefer scrolling
  // to tab cycling.
  if (auto* vtc = VerticalTabController::From(browser_);
      vtc->ShouldShowCruxVerticalTabs()) {
    return RootView::OnMouseWheel(event);
  }

  return BrowserRootView::OnMouseWheel(event);
}

void CruxBrowserRootView::OnNativeThemeUpdated(
    ui::NativeTheme* observed_theme) {
  ThemeChanged();
}

BEGIN_METADATA(CruxBrowserRootView)
END_METADATA
