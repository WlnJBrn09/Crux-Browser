/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/toolbar/crux_browser_app_menu_button.h"

#include <memory>

#include "base/check_deref.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/color/chrome_color_id.h"
#include "chrome/browser/ui/layout_constants.h"
#include "chrome/browser/ui/toolbar/app_menu_icon_controller.h"
#include "chrome/browser/ui/views/toolbar/toolbar_view.h"
#include "components/prefs/pref_service.h"
#include "crux/browser/ui/color/crux_color_id.h"
#include "crux/browser/ui/page_info/features.h"
#include "crux/browser/ui/toolbar/crux_app_menu_model.h"
#include "crux/browser/ui/toolbars_small_icons.h"
#include "crux/common/pref_names.h"
#include "crux/components/vector_icons/vector_icons.h"
#include "ui/base/metadata/metadata_impl_macros.h"
#include "ui/base/models/image_model.h"
#include "ui/color/color_provider.h"
#include "ui/gfx/geometry/insets.h"
#include "ui/views/border.h"

namespace {

constexpr int kBrandedBorderThickness = 1;
constexpr int kBrandedLabelExtraSpacing = 3;

int GetBrandedIconSize() {
  return crux::GetToolbarsIconSize().value_or(24);
}

bool ShowBrandedIcon() {
  return page_info::features::IsShowCruxShieldsInPageInfoEnabled();
}

}  // namespace

CruxBrowserAppMenuButton::CruxBrowserAppMenuButton(ToolbarView* toolbar_view)
    : BrowserAppMenuButton(toolbar_view),
      toolbar_view_(CHECK_DEREF(toolbar_view)) {
  if (ShowBrandedIcon()) {
    // Increase spacing between label and icon since the branded icon has no
    // built-in left padding.
    SetImageLabelSpacing(GetImageLabelSpacing() + kBrandedLabelExtraSpacing);

    // Listen for pref changes to update the icon.
    pref_change_registrar_.Init(
        toolbar_view_->browser()->GetProfile()->GetPrefs());
    pref_change_registrar_.Add(
        kCruxSubtleAppMenuLogo,
        base::BindRepeating(&CruxBrowserAppMenuButton::UpdateIcon,
                            base::Unretained(this)));
  }
}

CruxBrowserAppMenuButton::~CruxBrowserAppMenuButton() = default;

void CruxBrowserAppMenuButton::ShowMenuWithFlags(int run_types) {
  if (IsMenuShowing()) {
    return;
  }
  // The action-based upstream menu does not use CruxAppMenuModel.
  auto* browser = toolbar_view_->browser();
  RunMenu(
      std::make_unique<CruxAppMenuModel>(
          &*toolbar_view_, browser, toolbar_view_->app_menu_icon_controller(),
          CruxAppMenuModel::GetAlertItemForRunningTutorial(browser)),
      browser, run_types);
}

std::optional<SkColor> CruxBrowserAppMenuButton::GetHighlightTextColor() const {
  return std::nullopt;
}

std::optional<SkColor> CruxBrowserAppMenuButton::GetColorForSeverity() const {
  const auto* const color_provider = GetColorProvider();
  switch (type_and_severity_.severity) {
    case AppMenuIconController::Severity::kNone:
      return std::nullopt;
    case AppMenuIconController::Severity::kLow:
      return color_provider->GetColor(kColorAppMenuHighlightSeverityLow);
    case AppMenuIconController::Severity::kMedium:
      return color_provider->GetColor(kColorAppMenuHighlightSeverityMedium);
    case AppMenuIconController::Severity::kHigh:
      return color_provider->GetColor(kColorAppMenuHighlightSeverityHigh);
  }
}

std::optional<SkColor> CruxBrowserAppMenuButton::GetHighlightColor() const {
  return GetColorForSeverity();
}

SkColor CruxBrowserAppMenuButton::GetForegroundColor(ButtonState state) const {
  std::optional<SkColor> color = GetColorForSeverity();
  return color.has_value() ? color.value()
                           : BrowserAppMenuButton::GetForegroundColor(state);
}

bool CruxBrowserAppMenuButton::ShouldPaintBorder() const {
  return true;
}

bool CruxBrowserAppMenuButton::ShouldBlendHighlightColor() const {
  return true;
}

void CruxBrowserAppMenuButton::UpdateLayoutInsets() {
  // Same Insets for W/O Label.
  SetLayoutInsets(::GetLayoutInsets(TOOLBAR_BUTTON));
  if (ShowBrandedIcon()) {
    if (crux::IsToolbarsSmallIconsEnabled()) {
      // The branded icon has no built-in padding, so add extra horizontal
      // space (left 1, right 3) beyond the standard toolbar button insets.
      SetLayoutInsetDelta(gfx::Insets::TLBR(0, 1, 0, 3));
    } else {
      // The branded app menu icon is larger than a standard icon. Use insets
      // delta to compensate for the difference.
      SetLayoutInsetDelta(gfx::Insets::TLBR(-1, 2, -1, 4));
    }
  }
}

void CruxBrowserAppMenuButton::UpdateIcon() {
  if (!ShowBrandedIcon()) {
    // Match other toolbar buttons while the app menu is open, unless a
    // severity color is showing. The branded logo is never tinted.
    const bool use_activated_color =
        IsActivated() && !GetColorForSeverity().has_value();
    for (auto state : kButtonStates) {
      const SkColor color =
          use_activated_color && state != views::Button::STATE_DISABLED
              ? GetColorProvider()->GetColor(kColorToolbarButtonActivated)
              : GetForegroundColor(state);
      SetImageModel(state, ui::ImageModel::FromVectorIcon(
                               kLeoBrowserMenuIcon, color, GetIconSize()));
    }
    return;
  }

  auto* prefs = toolbar_view_->browser()->GetProfile()->GetPrefs();
  auto& icon = prefs->GetBoolean(kCruxSubtleAppMenuLogo) ? kAppMenuOutlineIcon
                                                         : kAppMenuColorIcon;
  for (auto state : kButtonStates) {
    SetImageModel(
        state, ui::ImageModel::FromVectorIcon(icon, GetForegroundColor(state),
                                              GetBrandedIconSize()));
  }
}

void CruxBrowserAppMenuButton::UpdateColorsAndInsets() {
  BrowserAppMenuButton::UpdateColorsAndInsets();

  if (ShowBrandedIcon() && !IsLabelPresentAndVisible()) {
    // Draw a subtle border around the branded app menu button.
    auto border = views::CreateRoundedRectBorder(
        kBrandedBorderThickness, GetRoundedCornerRadius(),
        GetColorProvider()->GetColor(kColorToolbarButtonBorder));
    gfx::Insets extra_insets = GetTargetInsets() - border->GetInsets();
    SetBorder(views::CreatePaddedBorder(std::move(border), extra_insets));
  }
}

BEGIN_METADATA(CruxBrowserAppMenuButton)
END_METADATA
