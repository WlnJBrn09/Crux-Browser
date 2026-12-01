/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/crux_tooltips/crux_tooltip_label_button.h"

#include <utility>

#include "ui/base/cursor/cursor.h"

namespace crux_tooltips {

CruxTooltipLabelButton::CruxTooltipLabelButton(PressedCallback callback,
                                                 const std::u16string& text,
                                                 int button_context)
    : LabelButton(std::move(callback), text, button_context) {}

CruxTooltipLabelButton::~CruxTooltipLabelButton() = default;

ui::Cursor CruxTooltipLabelButton::GetCursor(const ui::MouseEvent& event) {
  if (!GetEnabled())
    return ui::Cursor();
  return ui::mojom::CursorType::kHand;
}

}  // namespace crux_tooltips
