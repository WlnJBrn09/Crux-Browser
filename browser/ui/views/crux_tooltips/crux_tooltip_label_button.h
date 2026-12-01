/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_TOOLTIPS_CRUX_TOOLTIP_LABEL_BUTTON_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_TOOLTIPS_CRUX_TOOLTIP_LABEL_BUTTON_H_

#include <string>

#include "ui/views/controls/button/label_button.h"

namespace crux_tooltips {

class CruxTooltipLabelButton : public views::LabelButton {
 public:
  // Creates a CruxTooltipLabelButton with pressed events sent to |callback|
  // and label |text|. |button_context| is a value from
  // views::style::TextContext and determines the appearance of |text|.
  explicit CruxTooltipLabelButton(
      PressedCallback callback = PressedCallback(),
      const std::u16string& text = std::u16string(),
      int button_context = views::style::CONTEXT_BUTTON);
  ~CruxTooltipLabelButton() override;

  CruxTooltipLabelButton(const CruxTooltipLabelButton&) = delete;
  CruxTooltipLabelButton& operator=(const CruxTooltipLabelButton&) = delete;

  // views::LabelButton:
  ui::Cursor GetCursor(const ui::MouseEvent& event) override;
};

}  // namespace crux_tooltips

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_TOOLTIPS_CRUX_TOOLTIP_LABEL_BUTTON_H_
