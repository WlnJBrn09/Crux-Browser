/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_TOOLBAR_CRUX_BOOKMARK_CONTEXT_MENU_CONTROLLER_H_
#define CRUX_BROWSER_UI_TOOLBAR_CRUX_BOOKMARK_CONTEXT_MENU_CONTROLLER_H_

#include <memory>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "crux/components/containers/buildflags/buildflags.h"
#include "chrome/browser/ui/bookmarks/bookmark_context_menu_controller.h"
#include "ui/gfx/native_ui_types.h"

#if BUILDFLAG(ENABLE_CONTAINERS)
#include "crux/browser/ui/containers/containers_bookmark_menu_model_delegate.h"
#endif

class BrowserWindowInterface;
class Profile;
class PrefService;

namespace bookmarks {
class BookmarkModel;
}

namespace containers {
class ContainersMenuModel;
}

class CruxBookmarkContextMenuController
    : public BookmarkContextMenuController {
 public:
  CruxBookmarkContextMenuController(
      gfx::NativeWindow parent_window,
      BookmarkContextMenuControllerDelegate* delegate,
      BrowserWindowInterface* browser,
      Profile* profile,
      BookmarkLaunchLocation opened_from,
      const std::vector<raw_ptr<const bookmarks::BookmarkNode,
                                VectorExperimental>>& selection,
      bool can_paste);

  CruxBookmarkContextMenuController(
      const CruxBookmarkContextMenuController&) = delete;
  CruxBookmarkContextMenuController& operator=(
      const CruxBookmarkContextMenuController&) = delete;

  ~CruxBookmarkContextMenuController() override;

#if BUILDFLAG(ENABLE_CONTAINERS)
  // Non-null when `MaybeAddContainersBookmarkSubmenu` added the submenu; used
  // by `CruxBookmarkContextMenu` to populate the views menu.
  containers::ContainersMenuModel* GetContainersBookmarkSubmenuModel();
#endif

  // ui::SimpleMenuModel::Delegate implementation:
  bool IsCommandIdChecked(int command_id) const override;
  bool IsCommandIdEnabled(int command_id) const override;
  bool IsCommandIdVisible(int command_id) const override;
  void ExecuteCommand(int command_id, int event_flags) override;

  std::u16string GetLabelForCommandId(int command_id) const override;

 private:
  FRIEND_TEST_ALL_PREFIXES(CruxBookmarkContextMenuControllerTest,
                           AddShowAllBookmarksButtonMenu);
  FRIEND_TEST_ALL_PREFIXES(CruxBookmarkContextMenuControllerTest,
                           ShowAllBookmarksButtonMenuCheckedState);

  void AddShowAllBookmarksButtonMenu();
#if BUILDFLAG(ENABLE_CONTAINERS)
  void MaybeAddContainersBookmarkSubmenu(Profile* profile, const GURL& url);
#endif

  void SetPrefsForTesting(PrefService* prefs);

  raw_ptr<BrowserWindowInterface> browser_ = nullptr;
  raw_ptr<PrefService> prefs_ = nullptr;
  raw_ptr<bookmarks::BookmarkModel> bookmark_model_ = nullptr;

#if BUILDFLAG(ENABLE_CONTAINERS)
  std::unique_ptr<containers::ContainersBookmarkMenuModelDelegate>
      containers_bookmark_menu_model_delegate_;
  std::unique_ptr<containers::ContainersMenuModel> containers_bookmark_submenu_;
#endif
};

#endif  // CRUX_BROWSER_UI_TOOLBAR_CRUX_BOOKMARK_CONTEXT_MENU_CONTROLLER_H_
