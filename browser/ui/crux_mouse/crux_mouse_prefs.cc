/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/crux_mouse/crux_mouse_prefs.h"

#include "components/pref_registry/pref_registry_syncable.h"
#include "components/prefs/pref_service.h"

namespace crux_mouse {

void RegisterProfilePrefs(user_prefs::PrefRegistrySyncable* registry) {
  registry->RegisterBooleanPref(kEnabled, true);
  registry->RegisterBooleanPref(kAccelerationEnabled, true);
  registry->RegisterDoublePref(kBaseSpeed, kDefaultBaseSpeed);
  registry->RegisterDoublePref(kMaxSpeed, kDefaultMaxSpeed);
  registry->RegisterBooleanPref(kArrowAccelerationEnabled, true);
  registry->RegisterDoublePref(kArrowBaseSpeed, kDefaultArrowBaseSpeed);
  registry->RegisterDoublePref(kArrowMaxSpeed, kDefaultArrowMaxSpeed);
}

MotionSettings GetMotionSettings(const PrefService& prefs) {
  return MotionSettings{
      .acceleration_enabled = prefs.GetBoolean(kAccelerationEnabled),
      .base_speed = prefs.GetDouble(kBaseSpeed),
      .max_speed = prefs.GetDouble(kMaxSpeed),
  }
      .Sanitized();
}

ArrowScrollSettings GetArrowScrollSettings(const PrefService& prefs) {
  return ArrowScrollSettings{
      .acceleration_enabled = prefs.GetBoolean(kArrowAccelerationEnabled),
      .base_speed = prefs.GetDouble(kArrowBaseSpeed),
      .max_speed = prefs.GetDouble(kArrowMaxSpeed),
  }
      .Sanitized();
}

}  // namespace crux_mouse
