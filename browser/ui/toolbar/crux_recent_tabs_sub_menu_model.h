/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_TOOLBAR_CRUX_RECENT_TABS_SUB_MENU_MODEL_H_
#define CRUX_BROWSER_UI_TOOLBAR_CRUX_RECENT_TABS_SUB_MENU_MODEL_H_

#include "chrome/browser/ui/tabs/recent_tabs_sub_menu_model.h"

class BrowserWindowInterface;

namespace ui {
class AcceleratorProvider;
}

class CruxRecentTabsSubMenuModel : public RecentTabsSubMenuModel {
 public:
  CruxRecentTabsSubMenuModel(ui::AcceleratorProvider* accelerator_provider,
                              BrowserWindowInterface* browser);

  CruxRecentTabsSubMenuModel(const CruxRecentTabsSubMenuModel&) = delete;
  CruxRecentTabsSubMenuModel& operator=(const CruxRecentTabsSubMenuModel&) =
      delete;

  ~CruxRecentTabsSubMenuModel() override;

  void ExecuteCommand(int command_id, int event_flags) override;
};

#endif  // CRUX_BROWSER_UI_TOOLBAR_CRUX_RECENT_TABS_SUB_MENU_MODEL_H_
