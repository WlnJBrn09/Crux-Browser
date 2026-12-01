/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_PAGE_INFO_CRUX_PAGE_INFO_BUBBLE_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_PAGE_INFO_CRUX_PAGE_INFO_BUBBLE_VIEW_H_

#include <utility>

#include "crux/browser/crux_shields/crux_shields_tab_helper.h"
#include "crux/browser/ui/views/page_info/crux_page_info_tab_switcher.h"
#include "chrome/browser/ui/views/page_info/page_info_bubble_view.h"
#include "ui/base/metadata/metadata_header_macros.h"

class CruxShieldsPageInfoView;

// Crux-customized version of Chromium's page info bubble, which displays
// shields, permission, and security information for the current site.
class CruxPageInfoBubbleView
    : public PageInfoBubbleView,
      public crux_shields::CruxShieldsTabHelper::Observer {
  METADATA_HEADER(CruxPageInfoBubbleView, PageInfoBubbleView)

 public:
  CruxPageInfoBubbleView(const CruxPageInfoBubbleView&) = delete;
  CruxPageInfoBubbleView& operator=(const CruxPageInfoBubbleView&) = delete;

  ~CruxPageInfoBubbleView() override;

  // Opens the Shields page after Shields has detected repeated reloads.
  void OpenShieldsPageAfterRepeatedReloads();

  // PageInfoBubbleView:
  void OpenMainPage(base::OnceClosure initialized_callback) override;
  void AnnouncePageOpened(std::u16string announcement) override;

  // views::View:
  gfx::Size CalculatePreferredSize(
      const views::SizeBounds& available_size) const override;
  void ChildPreferredSizeChanged(View* child) override;

  // WebContentsObserver:
  void PrimaryPageChanged(content::Page& page) override;
  void DidFinishNavigation(
      content::NavigationHandle* navigation_handle) override;

  // crux_shields::CruxShieldsTabHelper::Observer:
  void OnResourcesChanged() override;
  void OnShieldsEnabledChanged() override;

  // Returns the tab that should be shown when the bubble view is opened.
  CruxPageInfoTabSwitcher::Tab GetInitialTab();

 private:
  friend class PageInfoBubbleView;

  template <typename... Args>
  explicit CruxPageInfoBubbleView(Args&&... args)
      : PageInfoBubbleView(std::forward<Args>(args)...) {
    InitializeView();
  }

  // Performs view initialization.
  void InitializeView();

  // Applies Crux-specific customizations to the Chromium page info views.
  void CustomizeChromiumViews();

  // Sets the currently active tab.
  void SwitchToTab(CruxPageInfoTabSwitcher::Tab tab);

  // Updates content visibility based on the current tab.
  void UpdateContentVisibilityForCurrentTab();

  // Returns a value indicating whether the specified child view was created by
  // the parent class and belongs in the "Site settings" tab.
  bool IsSiteSettingsChildView(views::View* view) const;

  // Returns a value indicating whether a subpage is currently active in the
  // site settings tab.
  bool IsSiteSettingsSubpageActive() const;

  // Returns the `CruxShieldsTabHelper` instance associated with this web
  // contents.
  crux_shields::CruxShieldsTabHelper* GetShieldsTabHelper();

  // Returns a value indicating whether Shields is enabled for the current tab.
  bool IsShieldsEnabledForWebContents();

  bool IsDisplayingSecurityInfo();

  // UI components.
  raw_ptr<CruxPageInfoTabSwitcher> tab_switcher_ = nullptr;
  raw_ptr<CruxShieldsPageInfoView> shields_page_view_ = nullptr;

  // Indicates whether customizations are being applied to the page info bubble.
  bool customize_view_ = false;
};

#endif  // CRUX_BROWSER_UI_VIEWS_PAGE_INFO_CRUX_PAGE_INFO_BUBBLE_VIEW_H_
