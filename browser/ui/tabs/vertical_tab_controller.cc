// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/tabs/public/vertical_tab_controller.h"

#include <utility>

#include "base/command_line.h"
#include "base/functional/bind.h"
#include "crux/browser/ui/focus_mode/focus_mode_controller.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/browser/ui/tabs/public/switches.h"
#include "build/build_config.h"
#include "chrome/browser/ui/exclusive_access/fullscreen_controller.h"
#include "chrome/browser/ui/tabs/features.h"
#include "chrome/common/pref_names.h"
#include "components/prefs/pref_service.h"

DEFINE_USER_DATA(VerticalTabController);

// static
VerticalTabController* VerticalTabController::From(
    BrowserWindowInterface* browser) {
  if (!browser) {
    return nullptr;
  }
  return Get(browser->GetUnownedUserDataHost());
}

// static
const VerticalTabController* VerticalTabController::From(
    const BrowserWindowInterface* browser) {
  if (!browser) {
    return nullptr;
  }
  return Get(browser->GetUnownedUserDataHost());
}

VerticalTabController::VerticalTabController(
    ui::UnownedUserDataHost& host,
    BrowserWindowInterface::Type type,
    PrefService* prefs,
    FocusModeController* focus_mode_controller)
    : type_(type),
      prefs_(prefs),
      focus_mode_controller_(focus_mode_controller),
      scoped_unowned_user_data_(host, *this) {}

VerticalTabController::~VerticalTabController() = default;

bool VerticalTabController::SupportsCruxVerticalTabs() const {
  if (base::CommandLine::ForCurrentProcess()->HasSwitch(
          tabs::switches::kDisableVerticalTabsSwitch)) {
    return false;
  }

  if (tabs::IsUpstreamVerticalTabsForceEnabled()) {
    // In case that Chromium's vertical tabs are enabled, we should not show
    // Crux's vertical tabs.
    return false;
  }

  if (base::FeatureList::IsEnabled(tabs::kTabStripUnification)) {
    // Our vertical tabs assume the horizontal tab strip region view is always a
    // `HorizontalTabStripRegionViewOld` (aliased as
    // `HorizontalTabStripRegionView`) and reach into its `tab_strip_` field
    // directly. Under `kTabStripUnification`, the horizontal region view can
    // instead be a `HorizontalTabStripRegionViewNew`, which has no such field,
    // so unsupported for now.
    return false;
  }

  return type_ == BrowserWindowInterface::TYPE_NORMAL;
}

bool VerticalTabController::ShouldShowCruxVerticalTabs() const {
  if (!SupportsCruxVerticalTabs()) {
    return false;
  }

  return prefs_->GetBoolean(crux_tabs::kVerticalTabsEnabled);
}

bool VerticalTabController::ShouldShowWindowTitleForVerticalTabs() const {
  if (!ShouldShowCruxVerticalTabs()) {
    return false;
  }

  if (focus_mode_controller_ && focus_mode_controller_->IsEnabled()) {
    return false;
  }

  return prefs_->GetBoolean(crux_tabs::kVerticalTabsShowTitleOnWindow);
}

bool VerticalTabController::IsFloatingVerticalTabsEnabled() const {
  if (!ShouldShowCruxVerticalTabs()) {
    return false;
  }

  if (ShouldHideVerticalTabsCompletelyWhenCollapsed()) {
    // In this case, we should support floating mode regardless of the setting
    // of kVerticalTabsFloatingEnabled.
    return true;
  }

  if (!ShouldShowVerticalTabToggleButton()) {
    // When the toggle button is hidden, there is no other way to expand
    // collapsed vertical tabs, so floating mode must stay on regardless of
    // the setting of kVerticalTabsFloatingEnabled.
    return true;
  }

  return prefs_->GetBoolean(crux_tabs::kVerticalTabsFloatingEnabled);
}

bool VerticalTabController::IsVerticalTabOnRight() const {
  return prefs_->GetBoolean(crux_tabs::kVerticalTabsOnRight);
}

bool VerticalTabController::ShouldHideVerticalTabsCompletelyWhenCollapsed()
    const {
  return base::FeatureList::IsEnabled(tabs::kCruxVerticalTabHideCompletely) &&
         prefs_->GetBoolean(
             crux_tabs::kVerticalTabsHideCompletelyWhenCollapsed);
}

bool VerticalTabController::ShouldShowVerticalTabToggleButton() const {
  if (!ShouldShowCruxVerticalTabs()) {
    return false;
  }

  return prefs_->GetBoolean(crux_tabs::kVerticalTabsShowToggleButton);
}

void VerticalTabController::ListenFullscreenChanges(
    FullscreenController& fullscreen_controller) {
  fullscreen_subscription_ =
      fullscreen_controller.RegisterOnFullscreenStateChanged(
          base::BindRepeating(&VerticalTabController::OnFullscreenStateChanged,
                              base::Unretained(this)));
}

base::CallbackListSubscription
VerticalTabController::RegisterOnFullscreenStateChanged(
    base::RepeatingClosure callback) {
  return fullscreen_state_changed_callbacks_.Add(std::move(callback));
}

void VerticalTabController::OnFullscreenStateChanged() {
  fullscreen_state_changed_callbacks_.Notify();
}
