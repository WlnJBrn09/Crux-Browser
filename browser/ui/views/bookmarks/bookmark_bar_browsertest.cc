/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/run_loop.h"
#include "base/scoped_observation.h"
#include "chrome/app/chrome_command_ids.h"
#include "chrome/browser/bookmarks/bookmark_model_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/views/bookmarks/bookmark_bar_view.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "components/bookmarks/browser/bookmark_model.h"
#include "components/bookmarks/browser/bookmark_utils.h"
#include "components/bookmarks/common/bookmark_pref_names.h"
#include "components/prefs/pref_service.h"
#include "content/public/test/browser_test.h"
#include "crux/browser/ui/browser_commands.h"
#include "crux/browser/ui/crux_view_ids.h"
#include "crux/browser/ui/views/bookmarks/bookmark_bar_instructions_view.h"
#include "crux/components/constants/pref_names.h"
#include "ui/views/controls/button/image_button.h"
#include "ui/views/controls/button/menu_button.h"
#include "ui/views/test/button_test_api.h"
#include "ui/views/view_observer.h"
#include "url/gurl.h"

namespace {

class InstructionViewVisibilityObserver : public views::ViewObserver {
 public:
  explicit InstructionViewVisibilityObserver(views::View* view);
  ~InstructionViewVisibilityObserver() override;

  // Runs a loop until visibility changes
  void Wait();

  // views::ViewObserver
  void OnViewVisibilityChanged(views::View* observed_view,
                               views::View* starting_view,
                               bool visible) override;

 protected:
  bool visibility_changed_ = false;
  base::ScopedObservation<views::View, views::ViewObserver> observation_{this};
  base::RunLoop run_loop_;
};

InstructionViewVisibilityObserver::InstructionViewVisibilityObserver(
    views::View* view) {
  observation_.Observe(view);
}

InstructionViewVisibilityObserver::~InstructionViewVisibilityObserver() {
  observation_.Reset();
}

void InstructionViewVisibilityObserver::OnViewVisibilityChanged(
    views::View* observed_view,
    views::View* starting_view,
    bool visible) {
  visibility_changed_ = true;
  if (run_loop_.running()) {
    run_loop_.Quit();
  }
}

void InstructionViewVisibilityObserver::Wait() {
  if (visibility_changed_) {
    return;
  }
  run_loop_.Run();
}

}  // namespace

class BookmarkBarTest : public InProcessBrowserTest {
 public:
  void SetUpOnMainThread() override {
    InProcessBrowserTest::SetUpOnMainThread();

    browser()->GetProfile()->GetPrefs()->SetBoolean(
        bookmarks::prefs::kShowBookmarkBar, true);
  }

  BrowserView* browser_view() {
    return BrowserView::GetBrowserViewForBrowser(browser());
  }

  BookmarkBarView* bookmark_bar() { return browser_view()->bookmark_bar(); }

  BookmarkBarInstructionsView* GetInstructionView() {
    for (views::View* child : bookmark_bar()->children()) {
      if (child->GetID() == CRUX_VIEW_ID_BOOKMARK_IMPORT_INSTRUCTION_VIEW) {
        return static_cast<BookmarkBarInstructionsView*>(child);
      }
    }
    return nullptr;
  }
};

IN_PROC_BROWSER_TEST_F(BookmarkBarTest, InstructionsViewTest) {
  EXPECT_TRUE(GetInstructionView()->GetVisible());
  InstructionViewVisibilityObserver observer(GetInstructionView());

  bookmarks::BookmarkModel* model =
      BookmarkModelFactory::GetForBrowserContext(browser()->GetProfile());
  model->AddURL(model->bookmark_bar_node(), 0, u"bookmark",
                GURL("http://example.com"));
  observer.Wait();
  EXPECT_FALSE(GetInstructionView()->GetVisible());
}

IN_PROC_BROWSER_TEST_F(BookmarkBarTest, PRE_DismissInstructions) {
  auto* instructions = GetInstructionView();
  ASSERT_TRUE(instructions);
  ASSERT_TRUE(instructions->GetVisible());
  auto* close =
      views::AsViewClass<views::ImageButton>(instructions->children().back());
  ASSERT_TRUE(close);
  views::test::ButtonTestApi(close).NotifyDefaultMouseClick();
  EXPECT_FALSE(instructions->GetVisible());
  EXPECT_FALSE(browser()->GetProfile()->GetPrefs()->GetBoolean(
      kShowBookmarkBarInstructions));

  auto* model =
      BookmarkModelFactory::GetForBrowserContext(browser()->GetProfile());
  const auto* node = model->AddURL(model->bookmark_bar_node(), 0, u"bookmark",
                                   GURL("https://example.com"));
  model->Remove(node, bookmarks::metrics::BookmarkEditSource::kOther,
                FROM_HERE);
  EXPECT_FALSE(instructions->GetVisible());
}

IN_PROC_BROWSER_TEST_F(BookmarkBarTest, DismissInstructions) {
  EXPECT_FALSE(browser()->GetProfile()->GetPrefs()->GetBoolean(
      kShowBookmarkBarInstructions));
  EXPECT_TRUE(!GetInstructionView() || !GetInstructionView()->GetVisible());
}

IN_PROC_BROWSER_TEST_F(BookmarkBarTest, DismissInstructionsInOtherWindows) {
  BookmarkBarInstructionsView other(browser());
  other.SetVisible(true);
  browser()->GetProfile()->GetPrefs()->SetBoolean(kShowBookmarkBarInstructions,
                                                  false);
  EXPECT_FALSE(other.GetVisible());
  EXPECT_FALSE(GetInstructionView()->GetVisible());
}

IN_PROC_BROWSER_TEST_F(BookmarkBarTest, AllBookmarksButtonVisibility) {
  // "All bookmarks button" gets visible when a node is added to the "other"
  // node
  auto is_all_bookmarks_button_visible = [&]() {
    return bookmark_bar()->all_bookmarks_button()->GetVisible();
  };

  EXPECT_FALSE(is_all_bookmarks_button_visible());

  bookmarks::BookmarkModel* model =
      BookmarkModelFactory::GetForBrowserContext(browser()->GetProfile());
  const auto* node = model->AddURL(model->bookmark_bar_node(), 0, u"bookmark",
                                   GURL("http://example.com"));
  model->Move(node, model->other_node(), 0);
  EXPECT_TRUE(is_all_bookmarks_button_visible());

  // Toggling the visibility preference should be applied
  crux::ToggleAllBookmarksButtonVisibility(browser());
  EXPECT_FALSE(is_all_bookmarks_button_visible());

  crux::ToggleAllBookmarksButtonVisibility(browser());
  EXPECT_TRUE(is_all_bookmarks_button_visible());

  // When all node is removed, all bookmarks button should be hidden
  bookmarks::RemoveAllBookmarks(model, node->url(), FROM_HERE);
  EXPECT_FALSE(is_all_bookmarks_button_visible());

  // Turning on the visibility pref doesn't show "All bookmarks button" when
  // there's no node in the "other" node
  crux::ToggleAllBookmarksButtonVisibility(browser());
  EXPECT_FALSE(is_all_bookmarks_button_visible());
}
