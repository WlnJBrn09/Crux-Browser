/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/crux_tooltips/crux_tooltip_popup.h"

#include <map>
#include <utility>

#include "base/check.h"
#include "base/time/time.h"
#include "crux/browser/ui/crux_tooltips/bounds_util.h"
#include "crux/grit/crux_generated_resources.h"
#include "crux/ui/color/nala/nala_color_id.h"
#include "build/build_config.h"
#include "ui/accessibility/ax_enums.mojom.h"
#include "ui/accessibility/ax_node_data.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/metadata/metadata_impl_macros.h"
#include "ui/color/color_provider.h"
#include "ui/compositor/layer.h"
#include "ui/decoration/shadow.h"
#include "ui/display/screen.h"
#include "ui/gfx/canvas.h"
#include "ui/gfx/color_palette.h"
#include "ui/gfx/geometry/insets.h"
#include "ui/gfx/geometry/point.h"
#include "ui/gfx/geometry/rect.h"
#include "ui/gfx/geometry/rounded_corners_f.h"
#include "ui/gfx/geometry/size.h"
#include "ui/gfx/geometry/vector2d.h"
#include "ui/gfx/skia_paint_util.h"
#include "ui/views/accessibility/view_accessibility.h"
#include "ui/views/border.h"
#include "ui/views/layout/box_layout.h"
#include "ui/views/widget/widget.h"

#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX)
#include "ui/views/widget/desktop_aura/desktop_native_widget_aura.h"
#endif

namespace {

constexpr gfx::Size kTooltipSize(434 + 15, 104 + 15);

constexpr int kShadowElevation = 5;

constexpr int kBorderThickness = 6;

constexpr SkColor kBorderColor = SkColorSetRGB(0xF7, 0x3A, 0x1C);

#if BUILDFLAG(IS_WIN)
constexpr int kCornerRadius = 0;
#elif BUILDFLAG(IS_MAC)
constexpr int kCornerRadius = 7;
#elif BUILDFLAG(IS_LINUX)
constexpr int kCornerRadius = 7;
#endif

}  // namespace

namespace crux_tooltips {

CruxTooltipPopup::CruxTooltipPopup(std::unique_ptr<CruxTooltip> tooltip)
    : tooltip_(std::move(tooltip)) {
  CreatePopup();

  GetViewAccessibility().SetRole(ax::mojom::Role::kAlertDialog);
  GetViewAccessibility().SetRoleDescription(l10n_util::GetStringUTF8(
      IDS_CRUX_TOOLTIPS_CRUX_TOOLTIP_ACCESSIBLE_NAME));

  display::Screen* screen = display::Screen::Get();
  if (screen) {
    screen->AddObserver(this);
  }
}

CruxTooltipPopup::~CruxTooltipPopup() {
  // To cleanup widget related stuffs.
  // This will fire OnWidgetDestroyed() notification.
  widget_.reset();

  display::Screen* screen = display::Screen::Get();
  if (screen) {
    screen->RemoveObserver(this);
  }
}

void CruxTooltipPopup::Show() {
  GetWidget()->ShowInactive();

  CruxTooltipDelegate* delegate = tooltip_->delegate();
  if (delegate) {
    delegate->OnTooltipShow(tooltip_->id());
  }
}

void CruxTooltipPopup::Close() {
  CruxTooltipDelegate* delegate = tooltip_->delegate();
  if (delegate) {
    delegate->OnTooltipClose(tooltip_->id());
  }

  CloseWidget();
}

void CruxTooltipPopup::CloseWidget() {
  CloseWidgetView();
}

void CruxTooltipPopup::OnOkButtonPressed() {
  tooltip_->PerformOkButtonAction();

  CruxTooltipDelegate* delegate = tooltip_->delegate();
  if (delegate) {
    delegate->OnTooltipOkButtonPressed(tooltip_->id());
  }

  Close();
}

void CruxTooltipPopup::OnCancelButtonPressed() {
  if (!tooltip_->attributes().cancel_button_enabled()) {
    return;
  }

  tooltip_->PerformCancelButtonAction();

  CruxTooltipDelegate* delegate = tooltip_->delegate();
  if (delegate) {
    delegate->OnTooltipCancelButtonPressed(tooltip_->id());
  }

  Close();
}

void CruxTooltipPopup::set_normalized_display_coordinates(double x, double y) {
  normalized_display_coordinate_x_ = x;
  normalized_display_coordinate_y_ = y;
}

void CruxTooltipPopup::set_display_work_area_insets(int x, int y) {
  display_work_area_inset_x_ = x;
  display_work_area_inset_y_ = y;
}

void CruxTooltipPopup::OnDisplaysRemoved(
    const display::Displays& old_displays) {
  // Called when |old_display| has been removed
  RecomputeAlignment();
}

void CruxTooltipPopup::OnDisplayMetricsChanged(const display::Display& display,
                                                uint32_t changed_metrics) {
  // Called when the metrics of a display change
  RecomputeAlignment();
}

void CruxTooltipPopup::OnDisplayChanged() {
  // Called with the display changes (color depth or resolution)
  RecomputeAlignment();
}

void CruxTooltipPopup::OnWorkAreaChanged() {
  // Called when the work area (the desktop area minus task bars, menu bars,
  // etc.) changes in size
  RecomputeAlignment();
}

void CruxTooltipPopup::OnPaintBackground(gfx::Canvas* canvas) {
  DCHECK(canvas);

  gfx::Rect bounds(GetWidget()->GetLayer()->bounds());
  bounds.Inset(-GetShadowMargin());

  const ui::ColorProvider* color_provider = GetColorProvider();
  CHECK(color_provider);

  // Draw border
  canvas->FillRect(gfx::Rect(0, 0, kBorderThickness, bounds.bottom()),
                   kBorderColor);

  // Draw drop shadow
  cc::PaintFlags shadow_flags;
  shadow_flags.setAntiAlias(true);
  const ui::decoration::ShadowDetails& shadow_details = GetShadowDetails();
  shadow_flags.setLooper(gfx::CreateShadowDrawLooper(shadow_details.spec));
  canvas->DrawRoundRect(bounds, kCornerRadius, shadow_flags);

  // Draw background
  cc::PaintFlags background_flags;
  background_flags.setAntiAlias(true);
  background_flags.setColor(
      color_provider->GetColor(nala::kColorContainerBackground));
  canvas->DrawRect(bounds, background_flags);
}

void CruxTooltipPopup::OnThemeChanged() {
  views::View::OnThemeChanged();

  SchedulePaint();
}

void CruxTooltipPopup::OnWidgetCreated(views::Widget* widget) {
  DCHECK(widget);

  gfx::Rect bounds = widget->GetWindowBoundsInScreen();
  const gfx::NativeView native_view = widget->GetNativeView();
  AdjustBoundsToFitWorkAreaForNativeView(&bounds, native_view);

  widget->SetBounds(bounds);
}

void CruxTooltipPopup::OnWidgetDestroyed(views::Widget* widget) {
  DCHECK(widget);

  DCHECK(widget_observation_.IsObservingSource(widget));
  widget_observation_.Reset();

  CruxTooltipDelegate* delegate = tooltip_->delegate();
  if (delegate) {
    delegate->OnTooltipWidgetDestroyed(tooltip_->id());
  }
}

void CruxTooltipPopup::OnWidgetBoundsChanged(views::Widget* widget,
                                              const gfx::Rect& new_bounds) {
  DCHECK(widget);
  widget_origin_ = new_bounds.origin();
}

///////////////////////////////////////////////////////////////////////////////

void CruxTooltipPopup::CreatePopup() {
  SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::Orientation::kVertical, gfx::Insets()));

  // Tooltip
  DCHECK(!tooltip_view_);
  tooltip_view_ =
      AddChildView(new CruxTooltipView(this, tooltip_->attributes()));

  CreateWidgetView();
}

gfx::Point CruxTooltipPopup::GetDefaultOriginForSize(const gfx::Size& size) {
  const gfx::Rect display_bounds =
      display::Screen::Get()->GetPrimaryDisplay().bounds();

  const gfx::Rect display_work_area =
      display::Screen::Get()->GetPrimaryDisplay().work_area();

  // Calculate position
  const double width = static_cast<double>(display_bounds.width());
  int x = static_cast<int>(width * normalized_display_coordinate_x_);
  x -= size.width() / 2.0;

  const double height = static_cast<double>(display_bounds.height());
  int y = static_cast<int>(height * normalized_display_coordinate_y_);
  y -= size.height() / 2.0;

  const gfx::Point origin(x, y);

  // Adjust to fit display work area
  gfx::Rect bounds(origin, size);
  bounds.AdjustToFit(display_work_area);

  // Apply insets
  const gfx::Vector2d insets(display_work_area_inset_x_,
                             display_work_area_inset_y_);
  bounds += insets;

  // Adjust to fit display work area
  bounds.AdjustToFit(display_work_area);

  return bounds.origin();
}

gfx::Rect CruxTooltipPopup::CalculateBounds(bool use_default_origin) {
  DCHECK(tooltip_view_);

  const gfx::Point origin = use_default_origin
                                ? GetDefaultOriginForSize(kTooltipSize)
                                : widget_origin_;
  return gfx::Rect(origin, kTooltipSize);
}

void CruxTooltipPopup::RecomputeAlignment() {
  if (!IsWidgetValid()) {
    return;
  }

  gfx::Rect bounds = GetWidget()->GetWindowBoundsInScreen();
  const gfx::NativeView native_view = GetWidget()->GetNativeView();
  AdjustBoundsToFitWorkAreaForNativeView(&bounds, native_view);

  GetWidget()->SetBounds(bounds);
}

const ui::decoration::ShadowDetails& CruxTooltipPopup::GetShadowDetails()
    const {
  return ui::decoration::ShadowDetails::Get(
      gfx::RoundedCornersF(kCornerRadius),
      ui::decoration::Shadow::MakeShadowValues(kShadowElevation));
}

gfx::Insets CruxTooltipPopup::GetShadowMargin() const {
  const ui::decoration::ShadowDetails& shadow_details = GetShadowDetails();
  gfx::Insets shadow_margin = gfx::ShadowValue::GetMargin(shadow_details.spec);
  shadow_margin.set_left(-kBorderThickness);
  shadow_margin.set_top(0);
  return shadow_margin;
}

void CruxTooltipPopup::CreateWidgetView() {
  // The widget instance is owned by its NativeWidget. For more details see
  // ui/views/widget/widget.h
  views::Widget::InitParams params(
      views::Widget::InitParams::CLIENT_OWNS_WIDGET,
      views::Widget::InitParams::TYPE_WINDOW_FRAMELESS);
  params.delegate = this;
  params.z_order = ui::ZOrderLevel::kFloatingWindow;
  params.opacity = views::Widget::InitParams::WindowOpacity::kTranslucent;
  params.shadow_type = views::Widget::InitParams::ShadowType::kNone;
  params.bounds = CalculateBounds(true);

  widget_ = std::make_unique<views::Widget>();
  widget_->set_focus_on_creation(false);
  widget_observation_.Observe(widget_.get());

#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX)
  // We want to ensure that this toast always goes to the native desktop,
  // not the Ash desktop (since there is already another toast contents view
  // there
  if (!params.parent) {
    DCHECK(!params.native_widget);
    params.native_widget = new views::DesktopNativeWidgetAura(widget_.get());
  }
#endif

  widget_->Init(std::move(params));
}

void CruxTooltipPopup::CloseWidgetView() {
  if (!GetWidget()) {
    DeleteDelegate();
    return;
  }

  if (GetWidget()->IsClosed()) {
    return;
  }

  GetWidget()->CloseNow();
}

bool CruxTooltipPopup::IsWidgetValid() const {
  return GetWidget() && !GetWidget()->IsClosed();
}

BEGIN_METADATA(CruxTooltipPopup)
END_METADATA

}  // namespace crux_tooltips
