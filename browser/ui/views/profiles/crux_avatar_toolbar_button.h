/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_PROFILES_CRUX_AVATAR_TOOLBAR_BUTTON_H_
#define CRUX_BROWSER_UI_VIEWS_PROFILES_CRUX_AVATAR_TOOLBAR_BUTTON_H_

#include <optional>

#include "chrome/browser/ui/views/profiles/avatar_toolbar_button.h"
#include "ui/base/metadata/metadata_header_macros.h"

class BrowserWindowInterface;

class CruxAvatarToolbarButton : public AvatarToolbarButton {
  METADATA_HEADER(CruxAvatarToolbarButton, AvatarToolbarButton)

 public:
  explicit CruxAvatarToolbarButton(BrowserWindowInterface* browser);
  CruxAvatarToolbarButton(const CruxAvatarToolbarButton&) = delete;
  CruxAvatarToolbarButton& operator=(const CruxAvatarToolbarButton&) = delete;
  ~CruxAvatarToolbarButton() override;

  // ToolbarButton:
  void SetHighlight(const std::u16string& highlight_text,
                    std::optional<SkColor> highlight_color) override;
  void UpdateColorsAndInsets() override;
  void OnThemeChanged() override;
  int GetIconSize() const override;

 private:
  // AvatarToolbarButton:
  base::WeakPtrFactory<CruxAvatarToolbarButton> weak_ptr_factory_{this};
};

#endif  // CRUX_BROWSER_UI_VIEWS_PROFILES_CRUX_AVATAR_TOOLBAR_BUTTON_H_
