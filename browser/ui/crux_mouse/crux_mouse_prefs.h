/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_MOUSE_CRUX_MOUSE_PREFS_H_
#define CRUX_BROWSER_UI_CRUX_MOUSE_CRUX_MOUSE_PREFS_H_

#include "crux/components/crux_mouse/common/crux_mouse_math.h"

class PrefService;

namespace user_prefs {
class PrefRegistrySyncable;
}

namespace crux_mouse {

inline constexpr char kEnabled[] = "crux.mouse.enabled";
inline constexpr char kAccelerationEnabled[] =
    "crux.mouse.acceleration_enabled";
inline constexpr char kBaseSpeed[] = "crux.mouse.base_speed";
inline constexpr char kMaxSpeed[] = "crux.mouse.max_speed";
inline constexpr char kArrowAccelerationEnabled[] =
    "crux.scroll.arrow_acceleration_enabled";
inline constexpr char kArrowBaseSpeed[] = "crux.scroll.arrow_base_speed";
inline constexpr char kArrowMaxSpeed[] = "crux.scroll.arrow_max_speed";

void RegisterProfilePrefs(user_prefs::PrefRegistrySyncable* registry);

// Current (sanitized) values from `prefs`.
MotionSettings GetMotionSettings(const PrefService& prefs);
ArrowScrollSettings GetArrowScrollSettings(const PrefService& prefs);

}  // namespace crux_mouse

#endif  // CRUX_BROWSER_UI_CRUX_MOUSE_CRUX_MOUSE_PREFS_H_
