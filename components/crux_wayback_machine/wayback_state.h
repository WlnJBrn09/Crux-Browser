/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WAYBACK_MACHINE_WAYBACK_STATE_H_
#define CRUX_COMPONENTS_CRUX_WAYBACK_MACHINE_WAYBACK_STATE_H_

enum class WaybackState {
  kInitial,       // Initial state.
  kNeedToCheck,   // Found current page is missing.
  kFetching,      // Asked to wayback machine.
  kFound,         // Wayback url is found but not loaded yet.
  kLoaded,        // Wayback url is loaded.
  kNotAvailable,  // wayback url is not available.
};

#endif  // CRUX_COMPONENTS_CRUX_WAYBACK_MACHINE_WAYBACK_STATE_H_
