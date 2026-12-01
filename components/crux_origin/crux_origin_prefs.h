/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_PREFS_H_
#define CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_PREFS_H_

class PrefRegistrySimple;

namespace crux_origin {

// Register local state preferences for Crux Origin system
void RegisterLocalStatePrefs(PrefRegistrySimple* registry);

}  // namespace crux_origin

#endif  // CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_PREFS_H_
