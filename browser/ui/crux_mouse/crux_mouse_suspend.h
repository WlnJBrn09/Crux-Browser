/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_MOUSE_CRUX_MOUSE_SUSPEND_H_
#define CRUX_BROWSER_UI_CRUX_MOUSE_CRUX_MOUSE_SUSPEND_H_

namespace crux_mouse {

// While one of these lives, Crux Mouse leaves its keys alone, e.g. so a menu
// that is driven with Ctrl held still gets Ctrl+arrows.
class ScopedSuspend {
 public:
  ScopedSuspend();
  ScopedSuspend(const ScopedSuspend&) = delete;
  ScopedSuspend& operator=(const ScopedSuspend&) = delete;
  ~ScopedSuspend();
};

bool IsSuspended();

}  // namespace crux_mouse

#endif  // CRUX_BROWSER_UI_CRUX_MOUSE_CRUX_MOUSE_SUSPEND_H_
