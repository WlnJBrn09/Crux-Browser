/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_EXTENSIONS_CRUX_EXTENSIONS_MENU_MAIN_PAGE_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_EXTENSIONS_CRUX_EXTENSIONS_MENU_MAIN_PAGE_VIEW_H_

#include <utility>

#include "chrome/browser/ui/views/extensions/extensions_menu_main_page_view.h"
#include "ui/base/metadata/metadata_header_macros.h"

class CruxExtensionsMenuMainPageView : public ExtensionsMenuMainPageView {
  METADATA_HEADER(CruxExtensionsMenuMainPageView, ExtensionsMenuMainPageView)

 public:
  template <typename... Args>
  explicit CruxExtensionsMenuMainPageView(Args&&... args)
      : ExtensionsMenuMainPageView(std::forward<Args>(args)...) {
    UpdateButtons();
  }
  ~CruxExtensionsMenuMainPageView() override;

  // CruxExtensionsMenuMainPageView:
  void OnThemeChanged() override;

 private:
  void UpdateButtons();
};

#endif  // CRUX_BROWSER_UI_VIEWS_EXTENSIONS_CRUX_EXTENSIONS_MENU_MAIN_PAGE_VIEW_H_
