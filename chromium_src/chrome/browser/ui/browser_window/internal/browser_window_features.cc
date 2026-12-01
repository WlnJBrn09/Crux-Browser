/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/browser/ui/browser_window/public/browser_window_features.h"

#include "crux/browser/ui/crux_browser_actions.h"
#include "crux/browser/ui/crux_browser_command_controller.h"
#include "crux/browser/ui/crux_browser_content_setting_bubble_model_delegate.h"
#include "crux/browser/ui/crux_browser_web_contents_delegate.h"
#include "crux/browser/ui/focus_mode/focus_mode_controller.h"
#include "crux/browser/ui/focus_mode/focus_mode_utils.h"
#include "crux/browser/ui/tabs/public/vertical_tab_controller.h"
#include "crux/browser/ui/toolbar/crux_location_bar_model_delegate.h"
#include "crux/browser/ui/views/side_panel/crux_side_panel_coordinator.h"
#include "chrome/browser/profiles/profile.h"

namespace {

std::unique_ptr<FocusModeController> CreateCruxFocusModeController(
    ui::UserDataFactoryWithOwner<BrowserWindowInterface>& factory,
    BrowserWindowInterface* browser) {
  if (!BrowserSupportsFocusMode(browser)) {
    return nullptr;
  }
  return factory.CreateInstance<FocusModeController>(
      *browser, browser->GetUnownedUserDataHost(),
      *browser->GetProfile()->GetPrefs());
}

std::unique_ptr<VerticalTabController> CreateCruxVerticalTabController(
    ui::UserDataFactoryWithOwner<BrowserWindowInterface>& factory,
    BrowserWindowInterface* browser,
    FocusModeController* focus_mode_controller) {
  return factory.CreateInstance<VerticalTabController>(
      *browser, browser->GetUnownedUserDataHost(), browser->GetType(),
      browser->GetProfile()->GetPrefs(), focus_mode_controller);
}

}  // namespace

#include <chrome/browser/ui/browser_window/internal/browser_window_features.cc>
