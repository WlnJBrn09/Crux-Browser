/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_BROWSER_APP_MENU_BUTTON_H_
#define CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_BROWSER_APP_MENU_BUTTON_H_

#include <optional>

#include "base/gtest_prod_util.h"
#include "base/memory/raw_ref.h"
#include "chrome/browser/ui/views/toolbar/browser_app_menu_button.h"
#include "components/prefs/pref_change_registrar.h"

class ToolbarView;

class CruxBrowserAppMenuButton : public BrowserAppMenuButton {
  METADATA_HEADER(CruxBrowserAppMenuButton, BrowserAppMenuButton)

 public:
  explicit CruxBrowserAppMenuButton(ToolbarView* toolbar_view);
  ~CruxBrowserAppMenuButton() override;

  void ShowMenuWithFlags(int run_types) override;

 private:
  FRIEND_TEST_ALL_PREFIXES(CruxAppMenuBrowserTest,
                           AppMenuButtonUpgradeAlertTest);

  std::optional<SkColor> GetColorForSeverity() const;

  // BrowserAppMenuButton:
  bool ShouldPaintBorder() const override;
  bool ShouldBlendHighlightColor() const override;
  std::optional<SkColor> GetHighlightTextColor() const override;
  std::optional<SkColor> GetHighlightColor() const override;
  SkColor GetForegroundColor(ButtonState state) const override;
  void UpdateLayoutInsets() override;
  void UpdateIcon() override;
  void UpdateColorsAndInsets() override;

  raw_ref<ToolbarView> toolbar_view_;
  PrefChangeRegistrar pref_change_registrar_;
};

#endif  // CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_BROWSER_APP_MENU_BUTTON_H_
