// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/views/crux_actions/crux_shields_toolbar_button.h"

#include <utility>

#include "base/functional/bind.h"
#include "crux/browser/ui/views/crux_actions/crux_shields_action_view.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "components/grit/crux_components_strings.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/metadata/metadata_impl_macros.h"
#include "ui/gfx/geometry/point.h"
#include "ui/views/controls/button/menu_button_controller.h"
#include "ui/views/view_class_properties.h"

CruxShieldsToolbarButton::CruxShieldsToolbarButton(
    BrowserWindowInterface* browser_window_interface,
    CreateWebUIBubbleManagerCallback create_bubble_manager_callback)
    : ToolbarButton(views::Button::PressedCallback()),
      controller_(std::make_unique<CruxShieldsActionController>(
          browser_window_interface,
          std::move(create_bubble_manager_callback))) {
  SetText(std::u16string());
  SetAccessibleName(l10n_util::GetStringUTF16(IDS_CRUX_SHIELDS));
  // Use the same element identifier as CruxShieldsActionView so that we can
  // find either of them in the BrowserElementsViews.
  SetProperty(views::kElementIdentifierKey,
              CruxShieldsActionView::kShieldsActionIcon);
  SetBorder(nullptr);

  // Match CruxShieldsActionView: MenuButtonController handles press so the
  // bubble closes when the button is clicked while already open.
  auto menu_button_controller = std::make_unique<views::MenuButtonController>(
      this,
      base::BindRepeating(&CruxShieldsToolbarButton::ButtonPressed,
                          weak_ptr_factory_.GetWeakPtr()),
      std::make_unique<views::Button::DefaultButtonControllerDelegate>(this));
  SetButtonController(std::move(menu_button_controller));

  controller_->SetOnStateChanged(
      base::BindRepeating(&CruxShieldsToolbarButton::OnControllerStateChanged,
                          weak_ptr_factory_.GetWeakPtr()));
  controller_->SetIconStyle(
      CruxShieldsActionController::IconStyle::kWebAppTitleBar);
  controller_->SetAnchorView(this);

  Update();
}

CruxShieldsToolbarButton::~CruxShieldsToolbarButton() = default;

void CruxShieldsToolbarButton::ButtonPressed() {
  controller_->OnButtonPressed();
}

void CruxShieldsToolbarButton::OnControllerStateChanged() {
  Update();
}

void CruxShieldsToolbarButton::Update() {
  controller_->RefreshButtonImages(this);
  PreferredSizeChanged();
}

views::Widget* CruxShieldsToolbarButton::GetBubbleWidget() {
  return controller_->GetBubbleWidget();
}

std::u16string CruxShieldsToolbarButton::GetRenderedTooltipText(
    const gfx::Point& p) const {
  return controller_->GetTooltipText();
}

void CruxShieldsToolbarButton::OnThemeChanged() {
  ToolbarButton::OnThemeChanged();
  // Bitmap icon already encodes state; re-resolve image from controller for
  // any color provider updates.
  Update();
}

BEGIN_METADATA(CruxShieldsToolbarButton)
END_METADATA
