/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_PROFILES_CRUX_INCOGNITO_MENU_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_PROFILES_CRUX_INCOGNITO_MENU_VIEW_H_

#include "crux/components/tor/buildflags/buildflags.h"
#include "chrome/browser/ui/views/profiles/incognito_menu_view.h"

class CruxIncognitoMenuView : public IncognitoMenuView {
 public:
  using IncognitoMenuView::IncognitoMenuView;

  CruxIncognitoMenuView(const CruxIncognitoMenuView&) = delete;
  CruxIncognitoMenuView& operator=(const CruxIncognitoMenuView&) = delete;
  ~CruxIncognitoMenuView() override = default;

  // ProfileMenuViewBase:
  void BuildMenu() override;
  void AddedToWidget() override;

 private:
  friend class IncognitoMenuView;

  // views::BubbleDialogDelegateView:
  std::u16string GetAccessibleWindowTitle() const override;

  // Button actions.
  void OnExitButtonClicked() override;

#if BUILDFLAG(ENABLE_TOR)
  void AddTorButton();
  void OnTorProfileButtonClicked();
#endif
};

#endif  // CRUX_BROWSER_UI_VIEWS_PROFILES_CRUX_INCOGNITO_MENU_VIEW_H_
