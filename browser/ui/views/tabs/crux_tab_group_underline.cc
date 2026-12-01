/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/tabs/crux_tab_group_underline.h"

#include <algorithm>

#include "crux/browser/ui/tabs/public/vertical_tab_controller.h"
#include "crux/browser/ui/views/tabs/crux_tab_group_header.h"
#include "cc/paint/paint_flags.h"
#include "chrome/browser/ui/layout_constants.h"
#include "chrome/browser/ui/tabs/features.h"
#include "chrome/browser/ui/views/tabs/tab_group_style_views.h"
#include "chrome/browser/ui/views/tabs/tab_group_views.h"
#include "ui/base/metadata/metadata_impl_macros.h"
#include "ui/gfx/canvas.h"
#include "ui/gfx/geometry/skia_conversions.h"
#include "ui/views/view_utils.h"

CruxTabGroupUnderline::CruxTabGroupUnderline(
    TabGroupViews* tab_group_views,
    const tab_groups::TabGroupId& group,
    const TabGroupStyleViews& style)
    : TabGroupUnderline(tab_group_views, group, style) {}

CruxTabGroupUnderline::~CruxTabGroupUnderline() = default;

void CruxTabGroupUnderline::UpdateBounds(const views::View* leading_view,
                                          const views::View* trailing_view) {
  TabGroupUnderline::UpdateBounds(leading_view, trailing_view);
  if (!ShouldShowCruxVerticalTabs() || !GetVisible()) {
    return;
  }

  const gfx::Rect tab_group_underline_bounds =
      CalculateTabGroupUnderlineBounds(this, leading_view, trailing_view);

  if (tab_group_underline_bounds.height() == 0) {
    SetVisible(false);
    return;
  }

  SetBounds(0, tab_group_underline_bounds.y(),
            TabGroupStyleViews::kStrokeThicknessForVerticalTabs,
            tab_group_underline_bounds.height());
}

gfx::Insets CruxTabGroupUnderline::GetInsetsForUnderline(
    const views::View* sibling_view) const {
  if (ShouldShowCruxVerticalTabs()) {
    return {};
  }

  if (!tabs::HorizontalTabsUpdateEnabled()) {
    return TabGroupUnderline::GetInsetsForUnderline(sibling_view);
  }

  // For horizontal tabs, the underline should be inset slightly within the
  // visual edges of the tab.
  int horizontal_inset =
      TabGroupUnderline::kStrokeThickness + tabs::kHorizontalTabInset;

  return gfx::Insets::VH(0, horizontal_inset);
}

gfx::Rect CruxTabGroupUnderline::CalculateTabGroupUnderlineBounds(
    const views::View* const underline_view,
    const views::View* const leading_view,
    const views::View* const trailing_view) const {
  if (!ShouldShowCruxVerticalTabs()) {
    return TabGroupUnderline::CalculateTabGroupUnderlineBounds(
        underline_view, leading_view, trailing_view);
  }

  // override bounds for vertical tabs mode.
  gfx::RectF leading_bounds = gfx::RectF(leading_view->bounds());
  ConvertRectToTarget(leading_view->parent(), underline_view->parent(),
                      &leading_bounds);
  leading_bounds.Inset(gfx::InsetsF(GetInsetsForUnderline(leading_view)));

  gfx::RectF trailing_bounds = gfx::RectF(trailing_view->bounds());
  ConvertRectToTarget(trailing_view->parent(), underline_view->parent(),
                      &trailing_bounds);
  trailing_bounds.Inset(gfx::InsetsF(GetInsetsForUnderline(trailing_view)));

  gfx::Rect group_bounds = ToEnclosingRect(leading_bounds);
  group_bounds.Union(ToEnclosingRect(trailing_bounds));
  return group_bounds;
}

void CruxTabGroupUnderline::OnPaint(gfx::Canvas* canvas) {
  if (!tabs::HorizontalTabsUpdateEnabled()) {
    return TabGroupUnderline::OnPaint(canvas);
  }

  SkColor color = tab_group_views_->GetGroupColor();
  if (!ShouldShowCruxVerticalTabs()) {
    color = SkColorSetA(color, 0.6 * 255);
  }

  SkPath path = style_->GetUnderlinePath(GetLocalBounds());
  cc::PaintFlags flags;
  flags.setAntiAlias(true);
  flags.setColor(color);
  flags.setStyle(cc::PaintFlags::kFill_Style);
  canvas->DrawPath(path, flags);
}

bool CruxTabGroupUnderline::ShouldShowCruxVerticalTabs() const {
  auto* vtc = VerticalTabController::From(
      tab_group_views_->GetBrowserWindowInterface());
  return vtc && vtc->ShouldShowCruxVerticalTabs();
}

// static
int CruxTabGroupUnderline::GetStrokeInset() {
  if (!tabs::HorizontalTabsUpdateEnabled()) {
    return TabGroupUnderline::GetStrokeInset();
  }
  return tabs::kHorizontalTabInset;
}

BEGIN_METADATA(CruxTabGroupUnderline)
END_METADATA
