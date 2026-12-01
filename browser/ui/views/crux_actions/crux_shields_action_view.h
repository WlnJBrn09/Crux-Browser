// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_ACTIONS_CRUX_SHIELDS_ACTION_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_ACTIONS_CRUX_SHIELDS_ACTION_VIEW_H_

#include <memory>

#include "base/functional/callback.h"
#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "crux/browser/ui/views/crux_actions/crux_shields_action_controller.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "ui/base/metadata/metadata_header_macros.h"
#include "ui/views/controls/button/label_button.h"
#include "ui/views/widget/widget.h"

class CruxShieldsActionView : public views::LabelButton {
  METADATA_HEADER(CruxShieldsActionView, views::LabelButton)
 public:
  DECLARE_CLASS_ELEMENT_IDENTIFIER_VALUE(kShieldsActionIcon);

  using CreateWebUIBubbleManagerCallback =
      CruxShieldsActionController::CreateWebUIBubbleManagerCallback;

  CruxShieldsActionView(
      BrowserWindowInterface* browser_window_interface,
      CreateWebUIBubbleManagerCallback create_bubble_manager_callback);
  CruxShieldsActionView(const CruxShieldsActionView&) = delete;
  CruxShieldsActionView& operator=(const CruxShieldsActionView&) = delete;
  ~CruxShieldsActionView() override;

  void Init();
  void Update();

  // views::LabelButton:
  std::unique_ptr<views::LabelButtonBorder> CreateDefaultBorder()
      const override;
  std::u16string GetRenderedTooltipText(const gfx::Point& p) const override;
  void OnThemeChanged() override;

  SkPath GetHighlightPath() const;
  views::Widget* GetBubbleWidget();

 private:
  void OnControllerStateChanged();
  void ButtonPressed();

  const raw_ptr<BrowserWindowInterface> browser_window_interface_ = nullptr;
  std::unique_ptr<CruxShieldsActionController> controller_;
  base::WeakPtrFactory<CruxShieldsActionView> weak_ptr_factory_{this};
};

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_ACTIONS_CRUX_SHIELDS_ACTION_VIEW_H_
