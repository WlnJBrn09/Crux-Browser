/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_LOCATION_BAR_CRUX_LOCATION_BAR_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_LOCATION_BAR_CRUX_LOCATION_BAR_VIEW_H_

#include <memory>
#include <vector>

#include "base/gtest_prod_util.h"
#include "base/types/pass_key.h"
#include "crux/browser/ui/views/toolbar/crux_toolbar_view.h"
#include "crux/browser/ui/views/view_shadow.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "chrome/browser/ui/views/location_bar/location_bar_view.h"
#include "ui/base/metadata/metadata_header_macros.h"

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
#include "crux/browser/ui/views/playlist/playlist_bubbles_controller.h"
#endif

class CruxActionsContainer;
class CruxActionsContainerTest;
class CruxShieldsPageInfoController;
class BrowserWindowInterface;
class PromotionButtonController;
class PromotionButtonView;
class RewardsBrowserTest;
class SkPath;

namespace policy {
FORWARD_DECLARE_TEST(CruxRewardsPolicyTest, RewardsIconIsHidden);
}

// The purposes of this subclass are to:
// - Add the CruxActionsContainer to the location bar
class CruxLocationBarView : public LocationBarView {
  METADATA_HEADER(CruxLocationBarView, LocationBarView)
 public:
  CruxLocationBarView(BrowserWindowInterface* browser,
                       Profile* profile,
                       CommandUpdater* command_updater,
                       Delegate* delegate,
                       bool is_popup_mode);
  ~CruxLocationBarView() override;

  CruxLocationBarView(const CruxLocationBarView&) = delete;
  CruxLocationBarView& operator=(const CruxLocationBarView&) = delete;

  void Init() override;
  void Update(content::WebContents* contents) override;
  CruxActionsContainer* GetCruxActionsContainer() { return crux_actions_; }

  // LocationBarView:
  // Views that locates at right side of upstream's trailing views.
  std::vector<views::View*> GetRightMostTrailingViews() override;
  views::View* GetSearchPromotionButton() const override;
  void RefreshBackground() override;
  void OnPaintBorder(gfx::Canvas* canvas) override;
  void OnOmniboxBlurred() override;
  void Layout(PassKey) override;
  void OnVisibleBoundsChanged() override;

  // LocationBarView:
  int GetMinimumTrailingWidth() const override;

  // views::View:
  gfx::Size GetMinimumSize() const override;
  void OnThemeChanged() override;
  void ChildVisibilityChanged(views::View* child) override;
  void AddedToWidget() override;
  int GetBorderRadius() const override;
  void FocusLocation(bool is_user_initiated,
                     bool clear_focus_if_failed) override;

  SkPath GetFocusRingHighlightPath() const;
  ContentSettingImageView* GetContentSettingsImageViewForTesting(size_t idx);
  CruxActionsContainer* crux_actions_contatiner_view() {
    return crux_actions_;
  }

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
  void ShowPlaylistBubble(
      playlist::PlaylistBubblesController::BubbleType type =
          playlist::PlaylistBubblesController::BubbleType::kInfer);
#endif

  void set_ignore_layout(base::PassKey<CruxToolbarView::LayoutGuard>,
                         bool ignore) {
    ignore_layout_ = ignore;
  }

 private:
  FRIEND_TEST_ALL_PREFIXES(policy::CruxRewardsPolicyTest, RewardsIconIsHidden);
  FRIEND_TEST_ALL_PREFIXES(CruxLocationBarViewBrowserTest,
                           SearchConversionButtonTest);
  friend class ::CruxActionsContainerTest;
  friend class ::RewardsBrowserTest;

  // LocationBarView:
  void OnChangedImpl(bool suppress_animations) override;

  void SetupShadow();

  // Prevent layout with invalid rect.
  // It also could make omnibox popup have wrong position.
  // See the comments of CruxToolbarView::Layout().
  bool ignore_layout_ = false;
  std::unique_ptr<ViewShadow> shadow_;
  raw_ptr<CruxActionsContainer> crux_actions_ = nullptr;
  std::unique_ptr<PromotionButtonController> promotion_controller_;
  raw_ptr<PromotionButtonView> promotion_button_ = nullptr;
  std::unique_ptr<CruxShieldsPageInfoController> shields_page_info_controller_;
};

#endif  // CRUX_BROWSER_UI_VIEWS_LOCATION_BAR_CRUX_LOCATION_BAR_VIEW_H_
