/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_APP_MENU_H_
#define CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_APP_MENU_H_

#include "base/memory/raw_ptr.h"
#include "crux/components/misc_metrics/menu_metrics.h"
#include "chrome/browser/ui/views/toolbar/app_menu.h"
#include "ui/base/mojom/menu_source_type.mojom.h"

class CruxAppMenu : public AppMenu {
 public:
  CruxAppMenu(BrowserWindowInterface* browser,
               ui::MenuModel* model,
               int run_types,
               base::RepeatingClosure on_menu_closed_callback);
  ~CruxAppMenu() override;

  CruxAppMenu(const CruxAppMenu&) = delete;
  CruxAppMenu& operator=(const CruxAppMenu&) = delete;

  BrowserWindowInterface* browser() { return browser_; }
  const BrowserWindowInterface* browser() const { return browser_; }

  // AppMenu overrides:
  void RunMenu(views::MenuButtonController* host,
               ui::mojom::MenuSourceType source_type =
                   ui::mojom::MenuSourceType::kNone) override;
  void ExecuteCommand(int command_id, int mouse_event_flags) override;
  void OnMenuClosed(views::MenuItemView* menu) override;

 private:
  void RecordMenuUsage(int command_id);

  // Update item's view as crux style.
  void UpdateMenuItemView();

  base::raw_ptr<misc_metrics::MenuMetrics> menu_metrics_;
};

#endif  // CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_APP_MENU_H_
