/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <memory>
#include <vector>

#include "chrome/browser/bookmarks/bookmark_model_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_commands.h"
#include "chrome/browser/ui/browser_tabstrip.h"
#include "chrome/browser/ui/tabs/split_tab_menu_model.h"
#include "chrome/browser/ui/tabs/split_tab_metrics.h"
#include "chrome/browser/ui/tabs/tab_menu_model_delegate.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "chrome/browser/ui/views/tabs/browser_tab_strip_controller.h"
#include "chrome/browser/ui/views/tabs/tab/tab_context_menu_controller.h"
#include "chrome/browser/ui/views/tabs/tab_strip.h"
#include "chrome/grit/generated_resources.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/ui_test_utils.h"
#include "components/bookmarks/browser/bookmark_model.h"
#include "components/bookmarks/browser/bookmark_utils.h"
#include "components/bookmarks/test/bookmark_test_helpers.h"
#include "components/grit/crux_components_strings.h"
#include "content/public/test/browser_test.h"
#include "crux/browser/ui/tabs/crux_tab_menu_model.h"
#include "crux/browser/ui/views/tabs/crux_browser_tab_strip_controller.h"
#include "crux/grit/crux_generated_resources.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "ui/base/l10n/l10n_util.h"
#include "url/gurl.h"

class CruxTabMenuBrowserTest : public InProcessBrowserTest {
 public:
  CruxTabMenuBrowserTest() = default;
  ~CruxTabMenuBrowserTest() override = default;

 protected:
  std::unique_ptr<TabContextMenuController> CreateMenuControllerAt(
      int tab_index) {
    auto* controller = static_cast<CruxBrowserTabStripController*>(
        BrowserView::GetBrowserViewForBrowser(browser())
            ->horizontal_tab_strip_for_testing()
            ->controller());

    return std::make_unique<TabContextMenuController>(
        browser()->tab_strip_model()->GetTabAtIndex(tab_index)->GetHandle(),
        controller);
  }

  ui::SimpleMenuModel* CreateMenuModelAt(
      TabContextMenuController* context_menu_controller,
      int tab_index) {
    auto model = std::make_unique<CruxTabMenuModel>(
        context_menu_controller, TabMenuModelDelegate::From(browser()),
        browser()->tab_strip_model(), tab_index);

    auto* model_ptr = model.get();
    context_menu_controller->LoadModel(std::move(model), model_ptr);

    return model_ptr;
  }
};

IN_PROC_BROWSER_TEST_F(CruxTabMenuBrowserTest, RequestedMenuOrderAndLabels) {
  auto* model =
      BookmarkModelFactory::GetForBrowserContext(browser()->GetProfile());
  bookmarks::test::WaitForBookmarkModelToLoad(model);

  auto menu = CreateMenuControllerAt(0);
  auto* menu_model = CreateMenuModelAt(menu.get(), 0);

  ASSERT_EQ(9u, menu_model->GetItemCount());

  EXPECT_EQ(TabStripModel::CommandNewTabToRight, menu_model->GetCommandIdAt(0));
  EXPECT_EQ(l10n_util::GetStringUTF16(IDS_CRUX_TAB_CXMENU_NEW_TAB),
            menu_model->GetLabelAt(0));

  EXPECT_EQ(TabStripModel::CommandCloseTab, menu_model->GetCommandIdAt(1));
  EXPECT_EQ(l10n_util::GetStringUTF16(IDS_CRUX_TAB_CXMENU_CLOSE_TAB),
            menu_model->GetLabelAt(1));

  EXPECT_EQ(TabStripModel::CommandAddToSplit, menu_model->GetCommandIdAt(2));
  EXPECT_EQ(l10n_util::GetStringUTF16(IDS_CRUX_TAB_CXMENU_OPEN_SPLIT_VIEW),
            menu_model->GetLabelAt(2));

  EXPECT_EQ(ui::MenuModel::TYPE_SEPARATOR, menu_model->GetTypeAt(3));

  EXPECT_EQ(TabStripModel::CommandReload, menu_model->GetCommandIdAt(4));
  EXPECT_EQ(l10n_util::GetStringUTF16(IDS_TAB_CXMENU_RELOAD),
            menu_model->GetLabelAt(4));

  EXPECT_EQ(TabStripModel::CommandDuplicate, menu_model->GetCommandIdAt(5));
  EXPECT_EQ(l10n_util::GetStringUTF16(IDS_TAB_CXMENU_DUPLICATE),
            menu_model->GetLabelAt(5));

  EXPECT_EQ(TabStripModel::CommandTogglePinned, menu_model->GetCommandIdAt(6));
  EXPECT_EQ(l10n_util::GetStringUTF16(IDS_TAB_CXMENU_PIN_TAB),
            menu_model->GetLabelAt(6));

  EXPECT_EQ(CruxTabMenuModel::kCommandBookmarkTab,
            menu_model->GetCommandIdAt(7));
  EXPECT_EQ(l10n_util::GetStringUTF16(IDS_CRUX_TAB_CXMENU_BOOKMARK_TAB),
            menu_model->GetLabelAt(7));

  EXPECT_EQ(CruxTabMenuModel::kCommandToggleFavoriteTab,
            menu_model->GetCommandIdAt(8));
  EXPECT_EQ(l10n_util::GetStringUTF16(IDS_CRUX_TAB_CXMENU_FAVORITE_TAB),
            menu_model->GetLabelAt(8));
}

IN_PROC_BROWSER_TEST_F(CruxTabMenuBrowserTest, BookmarkAndFavoriteActions) {
  auto* bookmark_model =
      BookmarkModelFactory::GetForBrowserContext(browser()->GetProfile());
  bookmarks::test::WaitForBookmarkModelToLoad(bookmark_model);

  const GURL url_a("https://example.com/a");
  const GURL url_b("https://example.com/b");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url_a));
  chrome::AddTabAt(browser(), url_b, -1, /*foreground=*/false);
  ASSERT_EQ(0, browser()->tab_strip_model()->active_index());

  // Bookmark inactive tab (index 1).
  {
    auto menu = CreateMenuControllerAt(1);
    auto* menu_model = CreateMenuModelAt(menu.get(), 1);
    auto idx =
        menu_model->GetIndexOfCommandId(CruxTabMenuModel::kCommandBookmarkTab);
    ASSERT_TRUE(idx.has_value());
    EXPECT_TRUE(menu_model->IsEnabledAt(*idx));
    menu_model->ActivatedAt(*idx);
    EXPECT_TRUE(bookmarks::IsBookmarkedByUser(bookmark_model, url_b));
  }

  // Favorite active tab (index 0) -> added to bookmarks bar.
  {
    auto menu = CreateMenuControllerAt(0);
    auto* menu_model = CreateMenuModelAt(menu.get(), 0);
    auto idx = menu_model->GetIndexOfCommandId(
        CruxTabMenuModel::kCommandToggleFavoriteTab);
    ASSERT_TRUE(idx.has_value());
    EXPECT_EQ(l10n_util::GetStringUTF16(IDS_CRUX_TAB_CXMENU_FAVORITE_TAB),
              menu_model->GetLabelAt(*idx));
    EXPECT_TRUE(menu_model->IsEnabledAt(*idx));
    menu_model->ActivatedAt(*idx);
    ASSERT_EQ(1u, bookmark_model->bookmark_bar_node()->children().size());
    EXPECT_EQ(url_a, bookmark_model->bookmark_bar_node()->children()[0]->url());
  }

  // Also keep a bookmark in Other Bookmarks; Unfavorite should only remove the
  // Bookmarks Bar entry.
  bookmark_model->AddNewURL(bookmark_model->other_node(), 0, u"Other A", url_a);

  {
    auto menu = CreateMenuControllerAt(0);
    auto* menu_model = CreateMenuModelAt(menu.get(), 0);
    auto idx = menu_model->GetIndexOfCommandId(
        CruxTabMenuModel::kCommandToggleFavoriteTab);
    ASSERT_TRUE(idx.has_value());
    EXPECT_EQ(l10n_util::GetStringUTF16(IDS_CRUX_TAB_CXMENU_UNFAVORITE_TAB),
              menu_model->GetLabelAt(*idx));
    menu_model->ActivatedAt(*idx);
    EXPECT_TRUE(bookmark_model->bookmark_bar_node()->children().empty());
    EXPECT_TRUE(bookmarks::IsBookmarkedByUser(bookmark_model, url_a));
  }
}

IN_PROC_BROWSER_TEST_F(CruxTabMenuBrowserTest,
                       SplitViewMenuCustomizationTest) {
  auto* tab_strip_model = browser()->tab_strip_model();

  // Create another normal tab.
  chrome::AddTabAt(browser(), GURL(), -1, /*foreground*/ true);

  // Now we have two normal tab at 0 and 1.
  EXPECT_EQ(2, tab_strip_model->count());
  EXPECT_EQ(1, tab_strip_model->active_index());
  {
    auto tab0_handle = tab_strip_model->GetTabAtIndex(0)->GetHandle();
    auto menu = CreateMenuControllerAt(1);
    CreateMenuModelAt(menu.get(), 1);
    menu->ExecuteCommand(TabStripModel::CommandCloseTab,
                         /*event_flags=*/0);
    EXPECT_EQ(1, tab_strip_model->count());
    EXPECT_EQ(0, tab_strip_model->active_index());
    EXPECT_EQ(tab0_handle, tab_strip_model->GetTabAtIndex(0)->GetHandle());
  }

  // Create another normal tab.
  chrome::AddTabAt(browser(), GURL(), -1, /*foreground*/ false);

  // Now we have two normal tab at 0 and 1.
  EXPECT_EQ(2, tab_strip_model->count());
  EXPECT_EQ(0, tab_strip_model->active_index());
  {
    auto tab0_handle = tab_strip_model->GetTabAtIndex(0)->GetHandle();
    auto menu = CreateMenuControllerAt(1);
    CreateMenuModelAt(menu.get(), 1);
    menu->ExecuteCommand(TabStripModel::CommandCloseTab,
                         /*event_flags=*/0);
    EXPECT_EQ(tab0_handle, tab_strip_model->GetTabAtIndex(0)->GetHandle());
  }

  // Now we have one normal tab at 0.
  EXPECT_EQ(1, tab_strip_model->count());
  EXPECT_EQ(0, tab_strip_model->active_index());

  // Check split view context menu with normal tab.
  {
    auto menu = CreateMenuControllerAt(0);
    auto* menu_model = CreateMenuModelAt(menu.get(), 0);
    auto index =
        menu_model->GetIndexOfCommandId(TabStripModel::CommandAddToSplit);
    ASSERT_TRUE(index.has_value());
    EXPECT_FALSE(menu_model->IsNewFeatureAt(*index));
  }

  // Create another normal tab.
  chrome::AddTabAt(browser(), GURL(), -1, /*foreground*/ true);

  // Now we have two normal tab at 0 and 1.
  EXPECT_EQ(2, tab_strip_model->count());
  EXPECT_EQ(1, tab_strip_model->active_index());

  // Create split tabs with tab at 1 and 2.
  chrome::NewSplitTab(browser(), split_tabs::SplitTabLayout::kSideBySide,
                      split_tabs::SplitTabCreatedSource::kTabContextMenu);

  // Now we have one normal tab at 0 and split tab at 1 and 2.
  EXPECT_EQ(3, tab_strip_model->count());
  EXPECT_EQ(2, tab_strip_model->active_index());

  // split tab's context menu has arrange command.
  {
    auto menu = CreateMenuControllerAt(2);
    auto* menu_model = CreateMenuModelAt(menu.get(), 2);
    auto index =
        menu_model->GetIndexOfCommandId(TabStripModel::CommandArrangeSplit);
    ASSERT_TRUE(index.has_value());
    EXPECT_FALSE(menu_model->IsNewFeatureAt(*index));

    auto tab1_handle = tab_strip_model->GetTabAtIndex(1)->GetHandle();
    menu->ExecuteCommand(TabStripModel::CommandCloseTab,
                         /*event_flags=*/0);
    EXPECT_EQ(2, tab_strip_model->count());
    EXPECT_EQ(1, tab_strip_model->active_index());
    EXPECT_EQ(tab1_handle, tab_strip_model->GetTabAtIndex(1)->GetHandle());
  }

  // Create split tabs with tab at 1 and 2.
  chrome::NewSplitTab(browser(), split_tabs::SplitTabLayout::kSideBySide,
                      split_tabs::SplitTabCreatedSource::kTabContextMenu);

  EXPECT_EQ(3, tab_strip_model->count());
  EXPECT_EQ(2, tab_strip_model->active_index());

  {
    auto tab2_handle = tab_strip_model->GetTabAtIndex(2)->GetHandle();
    auto menu = CreateMenuControllerAt(1);
    CreateMenuModelAt(menu.get(), 1);
    menu->ExecuteCommand(TabStripModel::CommandCloseTab,
                         /*event_flags=*/0);
    EXPECT_EQ(2, tab_strip_model->count());
    EXPECT_EQ(1, tab_strip_model->active_index());
    EXPECT_EQ(tab2_handle, tab_strip_model->GetTabAtIndex(1)->GetHandle());
  }

  // Create split tabs with tab at 1 and 2.
  chrome::NewSplitTab(browser(), split_tabs::SplitTabLayout::kSideBySide,
                      split_tabs::SplitTabCreatedSource::kTabContextMenu);

  EXPECT_EQ(3, tab_strip_model->count());
  EXPECT_EQ(2, tab_strip_model->active_index());

  {
    auto normal_tab_handle = tab_strip_model->GetTabAtIndex(0)->GetHandle();
    auto menu = CreateMenuControllerAt(0);
    menu->ExecuteCommand(TabStripModel::CommandCloseTab,
                         /*event_flags=*/0);
    EXPECT_EQ(2, tab_strip_model->count());
    EXPECT_EQ(1, tab_strip_model->active_index());
    EXPECT_NE(normal_tab_handle,
              tab_strip_model->GetTabAtIndex(0)->GetHandle());
    EXPECT_NE(normal_tab_handle,
              tab_strip_model->GetTabAtIndex(1)->GetHandle());
  }

  // Create another normal tab at 0.
  chrome::AddTabAt(browser(), GURL(), 0, /*foreground*/ true);

  EXPECT_EQ(3, tab_strip_model->count());
  EXPECT_EQ(0, tab_strip_model->active_index());

  {
    auto normal_tab_handle = tab_strip_model->GetTabAtIndex(0)->GetHandle();
    auto menu = CreateMenuControllerAt(0);
    menu->ExecuteCommand(TabStripModel::CommandCloseTab,
                         /*event_flags=*/0);
    EXPECT_EQ(2, tab_strip_model->count());
    EXPECT_NE(normal_tab_handle,
              tab_strip_model->GetTabAtIndex(0)->GetHandle());
    EXPECT_NE(normal_tab_handle,
              tab_strip_model->GetTabAtIndex(1)->GetHandle());
  }

  // Create another normal tab at 0.
  chrome::AddTabAt(browser(), GURL(), 0, /*foreground*/ false);
  tab_strip_model->ActivateTabAt(2);

  EXPECT_EQ(3, tab_strip_model->count());
  EXPECT_EQ(2, tab_strip_model->active_index());
  {
    auto menu = CreateMenuControllerAt(2);
    auto* menu_model = CreateMenuModelAt(menu.get(), 2);
    auto index =
        menu_model->GetIndexOfCommandId(TabStripModel::CommandArrangeSplit);
    ASSERT_TRUE(index);
    EXPECT_FALSE(menu_model->IsNewFeatureAt(*index));
    auto* arrange_split_menu_model =
        static_cast<CruxTabMenuModel*>(menu_model)
            ->arrange_split_view_submenu_for_testing();
    ASSERT_TRUE(arrange_split_menu_model);
    index = arrange_split_menu_model->GetIndexOfCommandId(
        SplitTabMenuModel::GetCommandIdInt(
            SplitTabMenuModel::CommandId::kReversePosition));
    ASSERT_TRUE(index);
    EXPECT_EQ(l10n_util::GetStringUTF16(IDS_IDC_SWAP_SPLIT_VIEW),
              arrange_split_menu_model->GetLabelAt(*index));
    index = arrange_split_menu_model->GetIndexOfCommandId(
        SplitTabMenuModel::GetCommandIdInt(
            SplitTabMenuModel::CommandId::kExitSplit));
    ASSERT_TRUE(index);
    EXPECT_EQ(l10n_util::GetStringUTF16(IDS_IDC_BREAK_TILE),
              arrange_split_menu_model->GetLabelAt(*index));
  }

  // Non active tab's context menu has swap menu when active tab is split tab.
  {
    auto menu = CreateMenuControllerAt(0);
    auto* menu_model = CreateMenuModelAt(menu.get(), 0);
    auto index = menu_model->GetIndexOfCommandId(
        TabStripModel::CommandSwapWithActiveSplit);
    ASSERT_TRUE(index.has_value());
    EXPECT_FALSE(menu_model->IsNewFeatureAt(*index));
  }
}

IN_PROC_BROWSER_TEST_F(CruxTabMenuBrowserTest,
                       SplitTabEntryIsLastInFirstSection) {
  auto* tab_strip_model = browser()->tab_strip_model();

  auto IsLastBeforeFirstSeparator = [](ui::SimpleMenuModel* model,
                                       int command_id) {
    auto cmd_index = model->GetIndexOfCommandId(command_id);
    if (!cmd_index) {
      return false;
    }
    for (size_t i = 0; i < model->GetItemCount(); i++) {
      if (model->GetTypeAt(i) == ui::MenuModel::TYPE_SEPARATOR) {
        return *cmd_index + 1 == i;
      }
    }
    return false;
  };

  // Case 1: Normal tab, no active split -> CommandAddToSplit.
  {
    auto menu = CreateMenuControllerAt(0);
    auto* menu_model = CreateMenuModelAt(menu.get(), 0);
    EXPECT_TRUE(IsLastBeforeFirstSeparator(menu_model,
                                           TabStripModel::CommandAddToSplit))
        << "Case 1: CommandAddToSplit should be last before first separator";
  }

  chrome::AddTabAt(browser(), GURL(), -1, /*foreground*/ true);
  ASSERT_EQ(2, tab_strip_model->count());
  chrome::NewSplitTab(browser(), split_tabs::SplitTabLayout::kSideBySide,
                      split_tabs::SplitTabCreatedSource::kTabContextMenu);
  ASSERT_EQ(3, tab_strip_model->count());
  ASSERT_EQ(2, tab_strip_model->active_index());

  // Case 2: Tab in split view -> CommandArrangeSplit.
  {
    auto menu = CreateMenuControllerAt(2);
    auto* menu_model = CreateMenuModelAt(menu.get(), 2);
    EXPECT_TRUE(IsLastBeforeFirstSeparator(menu_model,
                                           TabStripModel::CommandArrangeSplit))
        << "Case 2: CommandArrangeSplit should be last before first separator";
  }

  // Case 3: Normal tab while active tab is split -> CommandSwapWithActiveSplit.
  {
    auto menu = CreateMenuControllerAt(0);
    auto* menu_model = CreateMenuModelAt(menu.get(), 0);
    EXPECT_TRUE(IsLastBeforeFirstSeparator(
        menu_model, TabStripModel::CommandSwapWithActiveSplit))
        << "Case 3: CommandSwapWithActiveSplit should be last before first "
           "separator";
  }
}
