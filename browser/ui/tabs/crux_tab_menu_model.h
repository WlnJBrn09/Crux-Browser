/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_TABS_CRUX_TAB_MENU_MODEL_H_
#define CRUX_BROWSER_UI_TABS_CRUX_TAB_MENU_MODEL_H_

#include "base/gtest_prod_util.h"
#include "chrome/browser/ui/tabs/tab_menu_model.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "ui/menus/simple_menu_model.h"

class BrowserWindowInterface;

class CruxTabMenuModel : public TabMenuModel {
 public:
  static constexpr int kCommandBookmarkTab = 56900;
  static constexpr int kCommandToggleFavoriteTab = 56901;

  static_assert(TabStripModel::CommandRenameTab < kCommandBookmarkTab,
                "Crux tab menu commands must not overlap "
                "TabStripModel::ContextMenuCommand");

  CruxTabMenuModel(ui::SimpleMenuModel::Delegate* delegate,
                   TabMenuModelDelegate* tab_menu_model_delegate,
                   TabStripModel* tab_strip_model,
                   int index);
  CruxTabMenuModel(const CruxTabMenuModel&) = delete;
  CruxTabMenuModel& operator=(const CruxTabMenuModel&) = delete;
  ~CruxTabMenuModel() override;

  // TabMenuModel:
  bool IsItemCheckedAt(size_t index) const override;
  bool IsEnabledAt(size_t index) const override;
  bool IsVisibleAt(size_t index) const override;
  bool IsAlertedAt(size_t index) const override;
  void ActivatedAt(size_t index) override;
  void ActivatedAt(size_t index, int event_flags) override;

 private:
  FRIEND_TEST_ALL_PREFIXES(CruxTabMenuBrowserTest,
                           SplitViewMenuCustomizationTest);

  void Build(BrowserWindowInterface* browser_window,
             TabStripModel* tab_strip_model,
             int selected_index);
  bool IsCruxTabCommand(int command_id) const;
  bool CanBookmarkTab() const;
  bool IsTabFavorited() const;
  void BookmarkTab();
  void ToggleFavoriteTab();

  ui::SimpleMenuModel* arrange_split_view_submenu_for_testing() const {
    return arrange_split_view_submenu_.get();
  }
};

#endif  // CRUX_BROWSER_UI_TABS_CRUX_TAB_MENU_MODEL_H_
