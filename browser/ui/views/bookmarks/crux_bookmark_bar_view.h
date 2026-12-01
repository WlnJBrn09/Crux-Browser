/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_BOOKMARKS_CRUX_BOOKMARK_BAR_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_BOOKMARKS_CRUX_BOOKMARK_BAR_VIEW_H_

#include <memory>

#include "chrome/browser/ui/views/bookmarks/bookmark_bar_view.h"
#include "components/prefs/pref_member.h"
#include "ui/base/metadata/metadata_header_macros.h"

namespace bookmark_bar_api {
class BookmarkBarUIController;
}  // namespace bookmark_bar_api

class CruxBookmarkBarView : public BookmarkBarView {
  METADATA_HEADER(CruxBookmarkBarView, BookmarkBarView)
 public:
  CruxBookmarkBarView(
      BrowserWindowInterface* browser,
      std::unique_ptr<bookmark_bar_api::BookmarkBarUIController> controller,
      BrowserView* browser_view);
  ~CruxBookmarkBarView() override;

  // BookmarkBarView:
  bool UpdateOtherAndManagedButtonsVisibility() override;

 private:
  // Note that so-called "Others button" is renamed to "All bookmarks button"
  void OnShowAllBookmarksButtonPrefChanged();

  void MaybeUpdateOtherAndManagedButtonsVisibility();

  BooleanPrefMember show_all_bookmarks_button_pref_;
};

#endif  // CRUX_BROWSER_UI_VIEWS_BOOKMARKS_CRUX_BOOKMARK_BAR_VIEW_H_
