/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_TOOLTIPS_CRUX_TOOLTIP_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_TOOLTIPS_CRUX_TOOLTIP_VIEW_H_

#include "base/memory/raw_ptr.h"
#include "crux/browser/ui/crux_tooltips/crux_tooltip.h"
#include "crux/browser/ui/views/crux_tooltips/crux_tooltip_label_button.h"
#include "ui/base/metadata/metadata_impl_macros.h"
#include "ui/views/view.h"

namespace gfx {
class Canvas;
class Point;
}  // namespace gfx

namespace views {
class ImageView;
class Label;
class LabelButton;
class View;
}  // namespace views

namespace crux_tooltips {

class CruxTooltipPopup;

class CruxTooltipView : public views::View {
  METADATA_HEADER(CruxTooltipView, views::View)
 public:

  CruxTooltipView(CruxTooltipPopup* tooltip_popup,
                   const CruxTooltipAttributes& tooltip_attributes);
  ~CruxTooltipView() override;

  CruxTooltipView(const CruxTooltipView&) = delete;
  CruxTooltipView& operator=(const CruxTooltipView&) = delete;

  views::Button* ok_button_for_testing() const { return ok_button_; }
  views::Button* cancel_button_for_testing() const { return cancel_button_; }

  // views::InkDropHostView:
  bool OnMousePressed(const ui::MouseEvent& event) override;
  bool OnMouseDragged(const ui::MouseEvent& event) override;
  void OnMouseReleased(const ui::MouseEvent& event) override;
  void OnDeviceScaleFactorChanged(float old_device_scale_factor,
                                  float new_device_scale_factor) override;

 private:
  void CreateView();

  void Close();

  views::View* CreateHeaderView();

  views::ImageView* CreateIconView();

  views::Label* CreateTitleLabel();

  views::View* CreateButtonView();

  CruxTooltipLabelButton* CreateOkButton();
  void OnOkButtonPressed();

  CruxTooltipLabelButton* CreateCancelButton();
  void OnCancelButtonPressed();

  views::View* CreateBodyView();
  views::Label* CreateBodyLabel();

  void UpdateTitleLabelColors();
  void UpdateBodyLabelColors();
  void UpdateOkButtonColors();
  void UpdateCancelButtonColors();

  raw_ptr<CruxTooltipPopup> tooltip_popup_;
  CruxTooltipAttributes tooltip_attributes_;

  gfx::Point initial_mouse_pressed_location_;
  bool is_dragging_ = false;

  bool is_closing_ = false;

  raw_ptr<views::Label> title_label_ = nullptr;
  raw_ptr<views::Label> body_label_ = nullptr;

  raw_ptr<views::LabelButton> ok_button_ = nullptr;
  raw_ptr<views::LabelButton> cancel_button_ = nullptr;
};

}  // namespace crux_tooltips

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_TOOLTIPS_CRUX_TOOLTIP_VIEW_H_
