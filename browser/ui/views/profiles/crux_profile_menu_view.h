/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_PROFILES_CRUX_PROFILE_MENU_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_PROFILES_CRUX_PROFILE_MENU_VIEW_H_

#include "chrome/browser/ui/views/profiles/profile_menu_view.h"

class CruxProfileMenuView : public ProfileMenuView {
 public:
  CruxProfileMenuView(const CruxProfileMenuView&) = delete;
  CruxProfileMenuView& operator=(const CruxProfileMenuView&) = delete;
  ~CruxProfileMenuView() override = default;

 private:
  friend class ProfileMenuView;
  using ProfileMenuView::ProfileMenuView;

  void BuildFeatureButtons() override;
  void MaybeBuildCloseBrowsersButton() override;
};

#endif  // CRUX_BROWSER_UI_VIEWS_PROFILES_CRUX_PROFILE_MENU_VIEW_H_
