// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_VIEWS_EXTENSIONS_CRUX_EXTENSIONS_MENU_ENTRY_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_EXTENSIONS_CRUX_EXTENSIONS_MENU_ENTRY_VIEW_H_

#include <utility>

#include "chrome/browser/ui/views/extensions/extensions_menu_entry_view.h"

class CruxExtensionsMenuEntryView : public ExtensionsMenuEntryView {
 public:
  METADATA_HEADER(CruxExtensionsMenuEntryView, ExtensionsMenuEntryView)

 public:
  template <typename... Args>
  explicit CruxExtensionsMenuEntryView(Args&&... args)
      : ExtensionsMenuEntryView(std::forward<Args>(args)...) {
    Init();
  }
  ~CruxExtensionsMenuEntryView() override;

  // Overrides ExtensionsMenuEntryView:
  void UpdateContextMenuButton(
      ExtensionsMenuViewModel::ControlState button_state) override;

 private:
  // Applies Crux-specific styling to this entry's child views.
  void Init();
};

BEGIN_VIEW_BUILDER(/* no export */,
                   CruxExtensionsMenuEntryView,
                   ExtensionsMenuEntryView)
END_VIEW_BUILDER

DEFINE_VIEW_BUILDER(/* no export */, CruxExtensionsMenuEntryView)

#endif  // CRUX_BROWSER_UI_VIEWS_EXTENSIONS_CRUX_EXTENSIONS_MENU_ENTRY_VIEW_H_
