/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/tabs/crux_tab_menu_model.h"

#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "base/check.h"
#include "base/location.h"
#include "base/memory/raw_ptr.h"
#include "chrome/browser/bookmarks/bookmark_model_factory.h"
#include "chrome/browser/favicon/favicon_utils.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/bookmarks/bookmark_utils.h"
#include "chrome/browser/ui/browser_commands.h"
#include "chrome/browser/ui/browser_window.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/tabs/split_tab_menu_model.h"
#include "chrome/browser/ui/tabs/tab_menu_model_delegate.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/browser/ui/tabs/tab_strip_model_delegate.h"
#include "chrome/grit/generated_resources.h"
#include "components/bookmarks/browser/bookmark_client.h"
#include "components/bookmarks/browser/bookmark_model.h"
#include "components/bookmarks/browser/bookmark_node.h"
#include "components/bookmarks/browser/bookmark_utils.h"
#include "components/bookmarks/common/bookmark_metrics.h"
#include "components/tabs/public/tab_interface.h"
#include "content/public/browser/web_contents.h"
#include "crux/browser/ui/sidebar/sidebar_utils.h"
#include "crux/browser/ui/tabs/crux_split_tab_menu_model.h"
#include "crux/grit/crux_generated_resources.h"
#include "ui/base/interaction/element_identifier.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/models/image_model.h"
#include "ui/menus/simple_menu_model.h"
#include "url/gurl.h"

namespace {

struct SplitEntry {
  int command_id = 0;
  std::u16string label;
  ui::ImageModel icon;
  bool enabled = true;
  ui::ElementIdentifier element_id;
  raw_ptr<ui::MenuModel> submenu = nullptr;
};

std::vector<const bookmarks::BookmarkNode*> GetBookmarkBarNodesForURL(
    bookmarks::BookmarkModel* model,
    const GURL& url) {
  std::vector<const bookmarks::BookmarkNode*> bar_nodes;
  if (!model || !model->loaded() || !url.is_valid()) {
    return bar_nodes;
  }
  const bookmarks::BookmarkNode* local_bar = model->bookmark_bar_node();
  const bookmarks::BookmarkNode* account_bar =
      model->account_bookmark_bar_node();
  for (const bookmarks::BookmarkNode* node : model->GetNodesByURL(url)) {
    if (model->client()->IsNodeManaged(node)) {
      continue;
    }
    const bookmarks::BookmarkNode* parent = node->parent();
    if (parent && (parent == local_bar || parent == account_bar)) {
      bar_nodes.push_back(node);
    }
  }
  return bar_nodes;
}

}  // namespace

CruxTabMenuModel::CruxTabMenuModel(
    ui::SimpleMenuModel::Delegate* delegate,
    TabMenuModelDelegate* tab_menu_model_delegate,
    TabStripModel* tab_strip_model,
    int index)
    : TabMenuModel(delegate, tab_menu_model_delegate, tab_strip_model, index) {
  auto* tab = tab_strip_model->GetTabAtIndex(index);
  CHECK(tab);
  auto* browser_window = tab->GetBrowserWindowInterface();
  CHECK(browser_window);

  if (!tab_strip_model->delegate()->IsForWebApp()) {
    Build(browser_window, tab_strip_model, index);
  }
}

CruxTabMenuModel::~CruxTabMenuModel() = default;

bool CruxTabMenuModel::IsCruxTabCommand(int command_id) const {
  return command_id == kCommandBookmarkTab ||
         command_id == kCommandToggleFavoriteTab;
}

bool CruxTabMenuModel::IsItemCheckedAt(size_t index) const {
  if (IsCruxTabCommand(GetCommandIdAt(index))) {
    return false;
  }
  return TabMenuModel::IsItemCheckedAt(index);
}

bool CruxTabMenuModel::IsEnabledAt(size_t index) const {
  if (IsCruxTabCommand(GetCommandIdAt(index))) {
    return CanBookmarkTab();
  }
  return TabMenuModel::IsEnabledAt(index);
}

bool CruxTabMenuModel::IsVisibleAt(size_t index) const {
  if (IsCruxTabCommand(GetCommandIdAt(index))) {
    return true;
  }
  return TabMenuModel::IsVisibleAt(index);
}

bool CruxTabMenuModel::IsAlertedAt(size_t index) const {
  if (IsCruxTabCommand(GetCommandIdAt(index))) {
    return false;
  }
  return TabMenuModel::IsAlertedAt(index);
}

void CruxTabMenuModel::ActivatedAt(size_t index) {
  ActivatedAt(index, 0);
}

void CruxTabMenuModel::ActivatedAt(size_t index, int event_flags) {
  const int command_id = GetCommandIdAt(index);
  if (command_id == kCommandBookmarkTab) {
    BookmarkTab();
    return;
  }
  if (command_id == kCommandToggleFavoriteTab) {
    ToggleFavoriteTab();
    return;
  }
  TabMenuModel::ActivatedAt(index, event_flags);
}

void CruxTabMenuModel::Build(BrowserWindowInterface* browser_window,
                             TabStripModel* tab_strip_model,
                             int selected_index) {
  // Capture upstream's split-view item before rebuilding the menu.
  std::optional<SplitEntry> split_entry;
  auto* tab = tab_strip_model->GetTabAtIndex(selected_index);
  CHECK(tab);
  for (int cmd :
       {TabStripModel::CommandArrangeSplit, TabStripModel::CommandAddToSplit,
        TabStripModel::CommandSwapWithActiveSplit}) {
    if (auto idx = GetIndexOfCommandId(cmd)) {
      // The web panel's tab is a plain pinned tab and must never join a split.
      if (cmd != TabStripModel::CommandArrangeSplit &&
          (sidebar::IsWebPanelTab(tab) ||
           sidebar::IsWebPanelTabActive(browser_window))) {
        break;
      }
      SplitEntry entry;
      entry.command_id = cmd;
      entry.label =
          cmd == TabStripModel::CommandAddToSplit
              ? l10n_util::GetStringUTF16(IDS_CRUX_TAB_CXMENU_OPEN_SPLIT_VIEW)
              : GetLabelAt(*idx);
      entry.icon = GetIconAt(*idx);
      entry.enabled = IsEnabledAt(*idx);
      entry.element_id = GetElementIdentifierAt(*idx);
      if (GetTypeAt(*idx) == ui::MenuModel::TYPE_SUBMENU) {
        entry.submenu = GetSubmenuModelAt(*idx);
      }
      split_entry = std::move(entry);
      break;
    }
  }

  Clear();

  AddItemWithStringId(TabStripModel::CommandNewTabToRight,
                      IDS_CRUX_TAB_CXMENU_NEW_TAB);
  SetElementIdentifierAt(GetItemCount() - 1, kAddNewTabAdjacentMenuItem);

  AddItemWithStringId(TabStripModel::CommandCloseTab,
                      IDS_CRUX_TAB_CXMENU_CLOSE_TAB);

  if (split_entry) {
    if (split_entry->command_id == TabStripModel::CommandArrangeSplit) {
      arrange_split_view_submenu_ = std::make_unique<CruxSplitTabMenuModel>(
          tab_strip_model, SplitTabMenuModel::MenuSource::kTabContextMenu,
          selected_index);
      AddSubMenuWithStringId(TabStripModel::CommandArrangeSplit,
                             IDS_TAB_CXMENU_ARRANGE_SPLIT,
                             arrange_split_view_submenu_.get());
    } else if (split_entry->submenu) {
      AddSubMenu(split_entry->command_id, split_entry->label,
                 split_entry->submenu);
    } else {
      AddItem(split_entry->command_id, split_entry->label);
    }
    const size_t split_idx = GetItemCount() - 1;
    SetEnabledAt(split_idx, split_entry->enabled);
    SetIcon(split_idx, split_entry->icon);
    if (split_entry->element_id) {
      SetElementIdentifierAt(split_idx, split_entry->element_id);
    }
  }

  AddSeparator(ui::NORMAL_SEPARATOR);

  AddItemWithStringId(TabStripModel::CommandReload, IDS_TAB_CXMENU_RELOAD);

  AddItemWithStringId(TabStripModel::CommandDuplicate,
                      IDS_TAB_CXMENU_DUPLICATE);
  SetElementIdentifierAt(GetItemCount() - 1, kDuplicateMenuItem);

  const bool will_pin = tab_strip_model->WillContextMenuPin(tab->GetHandle());
  AddItemWithStringId(
      TabStripModel::CommandTogglePinned,
      will_pin ? IDS_TAB_CXMENU_PIN_TAB : IDS_TAB_CXMENU_UNPIN_TAB);

  AddItemWithStringId(kCommandBookmarkTab, IDS_CRUX_TAB_CXMENU_BOOKMARK_TAB);

  AddItemWithStringId(kCommandToggleFavoriteTab,
                      IsTabFavorited() ? IDS_CRUX_TAB_CXMENU_UNFAVORITE_TAB
                                       : IDS_CRUX_TAB_CXMENU_FAVORITE_TAB);
}

bool CruxTabMenuModel::CanBookmarkTab() const {
  if (!tab_interface_) {
    return false;
  }
  auto* browser_window = tab_interface_->GetBrowserWindowInterface();
  if (!browser_window || !chrome::CanBookmarkCurrentTab(browser_window)) {
    return false;
  }
  content::WebContents* web_contents = tab_interface_->GetContents();
  if (!web_contents) {
    return false;
  }
  GURL url;
  std::u16string title;
  return chrome::GetURLAndTitleToBookmark(web_contents, &url, &title);
}

bool CruxTabMenuModel::IsTabFavorited() const {
  if (!tab_interface_) {
    return false;
  }
  auto* browser_window = tab_interface_->GetBrowserWindowInterface();
  content::WebContents* web_contents = tab_interface_->GetContents();
  if (!browser_window || !web_contents) {
    return false;
  }
  auto* model =
      BookmarkModelFactory::GetForBrowserContext(browser_window->GetProfile());
  GURL url;
  std::u16string title;
  if (!chrome::GetURLAndTitleToBookmark(web_contents, &url, &title)) {
    return false;
  }
  return !GetBookmarkBarNodesForURL(model, url).empty();
}

void CruxTabMenuModel::BookmarkTab() {
  if (!CanBookmarkTab()) {
    return;
  }
  auto* browser_window = tab_interface_->GetBrowserWindowInterface();
  content::WebContents* web_contents = tab_interface_->GetContents();
  auto* model =
      BookmarkModelFactory::GetForBrowserContext(browser_window->GetProfile());
  GURL url;
  std::u16string title;
  if (!chrome::GetURLAndTitleToBookmark(web_contents, &url, &title)) {
    return;
  }
  if (!model->IsBookmarked(url) &&
      web_contents->GetBrowserContext()->IsOffTheRecord()) {
    favicon::SaveFaviconEvenIfInIncognito(web_contents);
  }
  const bool was_bookmarked_by_user = bookmarks::IsBookmarkedByUser(model, url);
  bookmarks::AddIfNotBookmarked(model, url, title);
  const bool is_bookmarked_by_user = bookmarks::IsBookmarkedByUser(model, url);
  if (browser_window->IsActive() && is_bookmarked_by_user) {
    BrowserWindow::FromBrowser(browser_window)
        ->ShowBookmarkBubble(url, was_bookmarked_by_user);
  }
}

void CruxTabMenuModel::ToggleFavoriteTab() {
  if (!CanBookmarkTab()) {
    return;
  }
  auto* browser_window = tab_interface_->GetBrowserWindowInterface();
  content::WebContents* web_contents = tab_interface_->GetContents();
  auto* model =
      BookmarkModelFactory::GetForBrowserContext(browser_window->GetProfile());
  GURL url;
  std::u16string title;
  if (!chrome::GetURLAndTitleToBookmark(web_contents, &url, &title)) {
    return;
  }

  std::vector<const bookmarks::BookmarkNode*> bar_nodes =
      GetBookmarkBarNodesForURL(model, url);
  if (!bar_nodes.empty()) {
    for (const bookmarks::BookmarkNode* node : bar_nodes) {
      model->Remove(node, bookmarks::metrics::BookmarkEditSource::kUser,
                    FROM_HERE);
    }
    return;
  }

  if (!model->IsBookmarked(url) &&
      web_contents->GetBrowserContext()->IsOffTheRecord()) {
    favicon::SaveFaviconEvenIfInIncognito(web_contents);
  }
  const bookmarks::BookmarkNode* bar = model->bookmark_bar_node();
  if (bar) {
    model->AddNewURL(bar, bar->children().size(), title, url);
  }
}
