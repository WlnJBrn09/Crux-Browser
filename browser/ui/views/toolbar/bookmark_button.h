/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_TOOLBAR_BOOKMARK_BUTTON_H_
#define CRUX_BROWSER_UI_VIEWS_TOOLBAR_BOOKMARK_BUTTON_H_

#include "chrome/browser/ui/views/toolbar/toolbar_button.h"
#include "ui/base/metadata/metadata_header_macros.h"

namespace crux {
void RestyleBookmarkLabel(views::Label* label);
}  // namespace crux

class CruxBookmarkButton : public ToolbarButton {
  METADATA_HEADER(CruxBookmarkButton, ToolbarButton)
 public:
  explicit CruxBookmarkButton(PressedCallback callback);
  CruxBookmarkButton(const CruxBookmarkButton&) = delete;
  CruxBookmarkButton& operator=(const CruxBookmarkButton&) = delete;
  ~CruxBookmarkButton() override;

  void SetToggled(bool on);
  void UpdateImageAndText();

  // ToolbarButton:
  void UpdateIcon() override;

 private:
  bool active_ = false;
};

#endif  // CRUX_BROWSER_UI_VIEWS_TOOLBAR_BOOKMARK_BUTTON_H_
