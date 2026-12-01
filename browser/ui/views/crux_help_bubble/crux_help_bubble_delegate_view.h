// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_HELP_BUBBLE_CRUX_HELP_BUBBLE_DELEGATE_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_HELP_BUBBLE_CRUX_HELP_BUBBLE_DELEGATE_VIEW_H_

#include <memory>
#include <string>

#include "ui/base/metadata/metadata_header_macros.h"
#include "ui/views/bubble/bubble_dialog_delegate_view.h"

class CruxHelpBubbleDelegateView : public views::BubbleDialogDelegateView {
  METADATA_HEADER(CruxHelpBubbleDelegateView, views::BubbleDialogDelegateView)
 public:

  explicit CruxHelpBubbleDelegateView(View* anchor_view,
                                       const std::string& text);
  CruxHelpBubbleDelegateView(const CruxHelpBubbleDelegateView&) = delete;
  CruxHelpBubbleDelegateView& operator=(const CruxHelpBubbleDelegateView&) =
      delete;
  ~CruxHelpBubbleDelegateView() override;

 private:
  // views::BubbleDialogDelegate
  std::unique_ptr<views::FrameView> CreateFrameView(
      views::Widget* widget) override;

  void SetUpLabel(views::Label* label,
                  const std::u16string& text,
                  int font_size,
                  gfx::Font::Weight font_weight);
};

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_HELP_BUBBLE_CRUX_HELP_BUBBLE_DELEGATE_VIEW_H_
