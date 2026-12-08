/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/location_bar/crux_location_bar_view.h"

#include <optional>
#include <utility>

#include "base/check.h"
#include "base/feature_list.h"
#include "crux/app/vector_icons/vector_icons.h"
#include "crux/browser/themes/crux_theme_service.h"
#include "crux/browser/ui/color/crux_color_id.h"
#include "crux/browser/ui/page_info/features.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/browser/ui/views/crux_actions/crux_actions_container.h"
#include "crux/browser/ui/views/location_bar/crux_search_conversion/promotion_button_controller.h"
#include "crux/browser/ui/views/location_bar/crux_search_conversion/promotion_button_view.h"
#include "crux/browser/ui/views/location_bar/crux_shields_page_info_controller.h"
#include "crux/browser/ui/views/toolbar/crux_toolbar_view.h"
#include "crux/components/commander/common/buildflags/buildflags.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/grit/crux_theme_resources.h"
#include "cc/paint/paint_flags.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/themes/theme_service_factory.h"
#include "chrome/browser/ui/layout_constants.h"
#include "chrome/browser/ui/omnibox/omnibox_controller.h"
#include "chrome/browser/ui/omnibox/omnibox_edit_model.h"
#include "chrome/browser/ui/omnibox/omnibox_theme.h"
#include "chrome/browser/ui/tabs/features.h"
#include "chrome/browser/ui/views/chrome_layout_provider.h"
#include "chrome/browser/ui/views/location_bar/location_bar_view.h"
#include "chrome/browser/ui/views/omnibox/omnibox_view_views.h"
#include "chrome/grit/branded_strings.h"
#include "components/grit/crux_components_strings.h"
#include "components/version_info/channel.h"
#include "content/public/browser/navigation_entry.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/metadata/metadata_impl_macros.h"
#include "ui/base/resource/resource_bundle.h"
#include "ui/compositor/layer.h"
#include "ui/gfx/canvas.h"
#include "ui/gfx/geometry/rect_f.h"
#include "ui/gfx/geometry/rounded_corners_f.h"
#include "ui/gfx/geometry/size.h"
#include "ui/gfx/geometry/skia_conversions.h"
#include "ui/gfx/image/image_skia.h"
#include "ui/gfx/paint_vector_icon.h"
#include "ui/views/controls/highlight_path_generator.h"

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
#include "crux/browser/ui/tabs/public/crux_tab_features.h"
#include "crux/browser/ui/views/page_action/playlist_page_action_controller.h"
#include "components/tabs/public/tab_interface.h"
#endif

#if BUILDFLAG(ENABLE_COMMANDER)
#include "crux/browser/ui/commander/commander_service_factory.h"
#include "crux/components/commander/browser/commander_frontend_delegate.h"
#include "crux/components/commander/common/features.h"
#endif

namespace {

class CruxLocationBarViewFocusRingHighlightPathGenerator
    : public views::HighlightPathGenerator {
 public:
  CruxLocationBarViewFocusRingHighlightPathGenerator() = default;
  CruxLocationBarViewFocusRingHighlightPathGenerator(
      const CruxLocationBarViewFocusRingHighlightPathGenerator&) = delete;
  CruxLocationBarViewFocusRingHighlightPathGenerator& operator=(
      const CruxLocationBarViewFocusRingHighlightPathGenerator&) = delete;

  // HighlightPathGenerator
  SkPath GetHighlightPath(const views::View* view) override {
    return static_cast<const CruxLocationBarView*>(view)
        ->GetFocusRingHighlightPath();
  }
};

std::optional<CruxColorIds> GetFocusRingColor(Profile* profile) {
  if (profile->IsGuestSession()) {
    // Don't update color.
    return std::nullopt;
  }

  return kColorLocationBarFocusRing;
}

}  // namespace

CruxLocationBarView::CruxLocationBarView(BrowserWindowInterface* browser,
                                           Profile* profile,
                                           CommandUpdater* command_updater,
                                           Delegate* delegate,
                                           bool is_popup_mode)
    : LocationBarView(browser,
                      profile,
                      command_updater,
                      delegate,
                      is_popup_mode) {}

CruxLocationBarView::~CruxLocationBarView() = default;

void CruxLocationBarView::Init() {
  // base method calls Update and Layout
  LocationBarView::Init();
  // Change focus ring highlight path
  views::FocusRing* focus_ring = views::FocusRing::Get(this);
  if (focus_ring) {
    focus_ring->SetPathGenerator(
        std::make_unique<
            CruxLocationBarViewFocusRingHighlightPathGenerator>());
    if (const auto color_id = GetFocusRingColor(GetProfile())) {
      focus_ring->SetColorId(color_id.value());
    }
  }

  if (PromotionButtonController::PromotionEnabled(GetProfile()->GetPrefs())) {
    promotion_button_ = AddChildView(std::make_unique<PromotionButtonView>());
    promotion_controller_ = std::make_unique<PromotionButtonController>(
        promotion_button_, omnibox_view_, browser());
  }

  if (page_info::features::IsShowCruxShieldsInPageInfoEnabled()) {
    shields_page_info_controller_ =
        std::make_unique<CruxShieldsPageInfoController>(location_icon_view());
  }

  // crux action buttons
  crux_actions_ = AddChildView(
      std::make_unique<CruxActionsContainer>(browser_, GetProfile()));
  crux_actions_->Init();
  // Call Update again to cause a Layout
  Update(nullptr);

  // Stop slide animation for all content settings views icon.
  for (ContentSettingImageView* content_setting_view : content_setting_views_) {
    content_setting_view->disable_animation();
  }
}

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
void CruxLocationBarView::ShowPlaylistBubble(
    playlist::PlaylistBubblesController::BubbleType type) {
  content::WebContents* const contents = GetWebContents();
  if (!contents) {
    return;
  }
  tabs::TabInterface* const tab =
      tabs::TabInterface::MaybeGetFromContents(contents);
  if (!tab) {
    return;
  }
  page_actions::PlaylistPageActionController* const controller =
      tabs::CruxTabFeatures::FromTabFeatures(tab->GetTabFeatures())
          ->playlist_page_action_controller();
  if (!controller) {
    return;
  }
  controller->ShowBubble(type);
}
#endif  // BUILDFLAG(ENABLE_PLAYLIST_WEBUI)

void CruxLocationBarView::Update(content::WebContents* contents) {
  // base Init calls update before our Init is run, so our children
  // may not be initialized yet
  if (crux_actions_) {
    crux_actions_->Update();
  }

  if (shields_page_info_controller_) {
    shields_page_info_controller_->UpdateWebContents(contents);
  }

  LocationBarView::Update(contents);
}

void CruxLocationBarView::OnOmniboxBlurred() {
#if BUILDFLAG(ENABLE_COMMANDER)
  if (base::FeatureList::IsEnabled(features::kCruxCommander)) {
    if (auto* commander_service =
            commander::CommanderServiceFactory::GetForBrowserContext(
                profile_)) {
      commander_service->Hide();
    }
  }
#endif
  LocationBarView::OnOmniboxBlurred();
}

void CruxLocationBarView::Layout(PassKey) {
  if (ignore_layout_) {
    return;
  }

  LayoutSuperclass<LocationBarView>(this);
}

void CruxLocationBarView::OnVisibleBoundsChanged() {
  if (ignore_layout_) {
    return;
  }

  LocationBarView::OnVisibleBoundsChanged();
}

void CruxLocationBarView::OnChangedImpl(bool suppress_animations) {
  if (crux_actions_) {
    crux_actions_->SetShouldHide(ShouldHidePageActionIcons());
  }

  if (promotion_controller_) {
    const bool show_button =
        promotion_controller_->ShouldShowSearchPromotionButton() &&
        !ShouldChipOverrideLocationIcon() && !ShouldShowKeywordBubble();
    promotion_controller_->Show(show_button);
  }

  // Invalidates the layout, so it picks up the visibility changes above.
  LocationBarView::OnChangedImpl(suppress_animations);
}

std::vector<views::View*> CruxLocationBarView::GetRightMostTrailingViews() {
  std::vector<views::View*> views;
  if (crux_actions_) {
    views.push_back(crux_actions_);
  }

  return views;
}

views::View* CruxLocationBarView::GetSearchPromotionButton() const {
  return promotion_button_;
}

void CruxLocationBarView::RefreshBackground() {
  LocationBarView::RefreshBackground();

  if (shadow_) {
    const bool show_shadow =
        IsMouseHovered() &&
        !GetOmniboxController()->edit_model()->is_caret_visible();
    shadow_->SetVisible(show_shadow);
    return;
  }
}

void CruxLocationBarView::OnPaintBorder(gfx::Canvas* canvas) {
  if (browser_->GetType() != BrowserWindowInterface::Type::TYPE_NORMAL) {
    LocationBarView::OnPaintBorder(canvas);
    return;
  }
  // A hairline frame rather than a shadow; the accent while editing.
  const bool editing =
      GetOmniboxController()->edit_model()->is_caret_visible();
  cc::PaintFlags flags;
  flags.setStyle(cc::PaintFlags::kStroke_Style);
  flags.setStrokeWidth(1);
  flags.setColor(GetColorProvider()->GetColor(
      editing ? ui::ColorId{kColorLocationBarFocusRing}
              : ui::ColorId{kColorLocationBarBorder}));
  gfx::RectF rect(GetLocalBounds());
  rect.Inset(0.5f);
  canvas->DrawRect(rect, flags);
}

int CruxLocationBarView::GetMinimumTrailingWidth() const {
  int trailing_width = LocationBarView::GetMinimumTrailingWidth();
  const int elem_pad =
      GetLayoutConstant(LayoutConstant::kLocationBarElementPadding);

  if (crux_actions_ && crux_actions_->GetVisible()) {
    trailing_width += crux_actions_->GetMinimumSize().width() + elem_pad;
  }

  return trailing_width;
}

gfx::Size CruxLocationBarView::GetMinimumSize() const {
  gfx::Size min_size = LocationBarView::GetMinimumSize();
  if (!IsInitialized()) {
    return min_size;
  }

  // Skip the additive formula for non-normal browser windows (popups, apps).
  //
  // The additive minimum-width formula produces a larger minimum width than
  // upstream's max(omnibox, leading+trailing) formula. For popup windows opened
  // via JavaScript (e.g. window.open(..., 'width=200')), Chromium's
  // popup-clamping code computes the on-screen position using the *requested*
  // width, then the window is later expanded to meet the minimum. If our
  // minimum exceeds the requested width, the position calculated for the
  // requested width is no longer valid for the actual (larger) window, causing
  // the popup to extend partially outside the work area. Verified by
  // PopupTest.OpenClampedToCurrentDisplay.
  if (browser_->GetType() != BrowserWindowInterface::Type::TYPE_NORMAL) {
    return min_size;
  }

  // Unlike upstream which uses max(omnibox, leading+trailing), reserve space
  // for all children simultaneously so the omnibox always has its minimum
  // alongside all visible decorations.
  const int padding =
      GetLayoutConstant(LayoutConstant::kLocationBarElementPadding);
  const int width = GetInsets().width() + GetMinimumLeadingWidth() + padding +
                    omnibox_view_->GetMinimumSize().width() +
                    GetMinimumTrailingWidth();
  min_size.set_width(width);
  return min_size;
}

void CruxLocationBarView::OnThemeChanged() {
  LocationBarView::OnThemeChanged();

  if (!IsInitialized()) {
    return;
  }

  Update(nullptr);
  SetupShadow();
}

void CruxLocationBarView::AddedToWidget() {
  SetupShadow();
}

void CruxLocationBarView::ChildVisibilityChanged(views::View* child) {
  LocationBarView::ChildVisibilityChanged(child);
  // Normally, PageActionIcons are in a container which is always visible, only
  // the size changes when an icon is shown or hidden. The LocationBarView
  // does not listen to ChildVisibilityChanged events so we must make we Layout
  // and re-caculate trailing decorator positions when a child changes.
  if (std::ranges::contains(GetLeftMostTrailingViews(), child) ||
      std::ranges::contains(GetRightMostTrailingViews(), child)) {
    DeprecatedLayoutImmediately();
    SchedulePaint();
  }
}

void CruxLocationBarView::SetupShadow() {
  const auto* const color_provider = GetColorProvider();
  if (!color_provider) {
    return;
  }

  const int radius = GetBorderRadius();
  ViewShadow::ShadowParameters shadow{
      .offset_x = 0,
      .offset_y = 1,
      .blur_radius = radius,
      .shadow_color = color_provider->GetColor(kColorLocationBarHoveredShadow)};

  shadow_ =
      std::make_unique<ViewShadow>(this, gfx::RoundedCornersF(radius), shadow);
}

int CruxLocationBarView::GetBorderRadius() const {
  return ChromeLayoutProvider::Get()->GetCornerRadiusMetric(
      views::Emphasis::kMaximum, size());
}

void CruxLocationBarView::FocusLocation(bool is_user_initiated,
                                         bool clear_focus_if_failed) {
  if (base::FeatureList::IsEnabled(tabs::kCruxSharedPinnedTabs) &&
      browser_->GetProfile()->GetPrefs()->GetBoolean(
          crux_tabs::kSharedPinnedTab)) {
    // When updating dummy contents, this could be called even when the widget
    // is inactive. We shouldn't focus the omnibox in that case.
    if (auto* widget = GetWidget(); !widget || !widget->IsActive()) {
      return;
    }
  }

  omnibox_view_->SetFocus(is_user_initiated);
}

SkPath CruxLocationBarView::GetFocusRingHighlightPath() const {
  const SkScalar radius = GetBorderRadius();
  return SkPath::RRect(gfx::RectToSkRect(GetLocalBounds()), radius, radius);
}

ContentSettingImageView*
CruxLocationBarView::GetContentSettingsImageViewForTesting(size_t idx) {
  DCHECK(idx < content_setting_views_.size());
  return content_setting_views_[idx];
}

BEGIN_METADATA(CruxLocationBarView)
END_METADATA
