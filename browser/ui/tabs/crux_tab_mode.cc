/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/tabs/crux_tab_mode.h"

#include "chrome/browser/ui/tabs/features.h"
#include "chrome/common/pref_names.h"
#include "components/prefs/pref_service.h"
#include "crux/browser/ui/focus_mode/focus_mode_prefs.h"

namespace crux_tabs {

namespace {

// Which prefs back vertical tabs depends on whether upstream's implementation
// or Crux's own is live.
const char* VerticalTabsEnabledPref() {
  return tabs::IsUpstreamVerticalTabsForceEnabled()
             ? prefs::kVerticalTabsEnabled
             : kVerticalTabsEnabled;
}

const char* VerticalTabsFloatingPref() {
  return tabs::IsUpstreamVerticalTabsForceEnabled()
             ? prefs::kVerticalTabsExpandOnHoverEnabled
             : kVerticalTabsFloatingEnabled;
}

bool GetBool(const PrefService& prefs, const char* name) {
  return prefs.FindPreference(name) && prefs.GetBoolean(name);
}

void SetBool(PrefService& prefs, const char* name, bool value) {
  if (prefs.FindPreference(name)) {
    prefs.SetBoolean(name, value);
  }
}

}  // namespace

CruxTabMode GetEffectiveCruxTabMode(const PrefService& prefs) {
  const bool vertical = GetBool(prefs, VerticalTabsEnabledPref());
  const bool focus = GetBool(prefs, focus_mode::kFocusModeEnabled);
  const bool auto_hide =
      GetBool(prefs, kVerticalTabsHideCompletelyWhenCollapsed) ||
      (GetBool(prefs, kVerticalTabsCollapsed) &&
       GetBool(prefs, VerticalTabsFloatingPref()));

  const int stored = prefs.GetInteger(kCruxTabMode);
  if (stored >= 0 && stored <= static_cast<int>(CruxTabMode::kMaxValue)) {
    switch (static_cast<CruxTabMode>(stored)) {
      case CruxTabMode::kCruxVertical:
        if (vertical && auto_hide) {
          return CruxTabMode::kCruxVertical;
        }
        break;
      case CruxTabMode::kClassicVertical:
        if (vertical && !auto_hide) {
          return CruxTabMode::kClassicVertical;
        }
        break;
      case CruxTabMode::kCruxHorizontal:
      case CruxTabMode::kCruxSafari:
        if (!vertical && focus) {
          return static_cast<CruxTabMode>(stored);
        }
        break;
      case CruxTabMode::kSafari:
      case CruxTabMode::kClassic:
        if (!vertical && !focus) {
          return static_cast<CruxTabMode>(stored);
        }
        break;
    }
  }

  if (vertical) {
    return auto_hide ? CruxTabMode::kCruxVertical
                     : CruxTabMode::kClassicVertical;
  }
  return focus ? CruxTabMode::kCruxHorizontal : CruxTabMode::kClassic;
}

bool IsSafariTabLayout(const PrefService& prefs) {
  const CruxTabMode mode = GetEffectiveCruxTabMode(prefs);
  return mode == CruxTabMode::kSafari || mode == CruxTabMode::kCruxSafari;
}

void SetCruxTabMode(PrefService& prefs,
                    PrefService* local_state,
                    CruxTabMode mode) {
  const bool vertical = mode == CruxTabMode::kCruxVertical ||
                        mode == CruxTabMode::kClassicVertical;
  const bool focus =
      mode == CruxTabMode::kCruxHorizontal || mode == CruxTabMode::kCruxSafari;
  // The stored mode goes first so that observers of the other prefs already
  // see the layout they belong to. Disable the outgoing mode before enabling
  // the incoming one so vertical tabs and focus mode never overlap, and enable
  // vertical tabs before updating collapse/hide prefs so the strip applies them.
  prefs.SetInteger(kCruxTabMode, static_cast<int>(mode));
  if (!focus) {
    SetBool(prefs, focus_mode::kFocusModeEnabled, false);
  }
  SetBool(prefs, VerticalTabsEnabledPref(), vertical);
  if (vertical) {
    const bool auto_hide = mode == CruxTabMode::kCruxVertical;
    SetBool(prefs, kVerticalTabsHideCompletelyWhenCollapsed, auto_hide);
    SetBool(prefs, VerticalTabsFloatingPref(), auto_hide);
    SetBool(prefs, kVerticalTabsCollapsed, auto_hide);
  }
  if (focus) {
    SetBool(prefs, focus_mode::kFocusModeEnabled, true);
  }
  if (local_state && local_state->FindPreference(kCompactHorizontalTabs)) {
    local_state->SetBoolean(kCompactHorizontalTabs, false);
  }
}

}  // namespace crux_tabs
