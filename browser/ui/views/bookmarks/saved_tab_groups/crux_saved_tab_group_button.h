/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_BOOKMARKS_SAVED_TAB_GROUPS_CRUX_SAVED_TAB_GROUP_BUTTON_H_
#define CRUX_BROWSER_UI_VIEWS_BOOKMARKS_SAVED_TAB_GROUPS_CRUX_SAVED_TAB_GROUP_BUTTON_H_

#include <utility>

#include "chrome/browser/ui/views/bookmarks/saved_tab_groups/saved_tab_group_button.h"

namespace tab_groups {

// A replacement for `SavedTabGroupButton` that matches the styling of Crux's
// tab group headers.
class CruxSavedTabGroupButton : public SavedTabGroupButton {
  METADATA_HEADER(CruxSavedTabGroupButton, SavedTabGroupButton)

 public:
  template <typename... Args>
  explicit CruxSavedTabGroupButton(Args&&... args)
      : SavedTabGroupButton(std::forward<Args>(args)...) {
    Initialize();
  }

  ~CruxSavedTabGroupButton() override;

  void PaintButtonContents(gfx::Canvas* canvas) override;

 private:
  void Initialize();
  void UpdateButtonLayout() override;
};

}  // namespace tab_groups

#endif  // CRUX_BROWSER_UI_VIEWS_BOOKMARKS_SAVED_TAB_GROUPS_CRUX_SAVED_TAB_GROUP_BUTTON_H_
