/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <ui/platform_window/extensions/wayland_extension.cc>

namespace ui {

bool WaylandToplevelExtension::GetCruxPointerState(CruxPointerState* state) {
  return false;
}

bool WaylandToplevelExtension::CruxWarpPointer(const gfx::PointF& location) {
  return false;
}

bool WaylandToplevelExtension::CruxPointerButton(int button, bool pressed) {
  return false;
}

bool WaylandToplevelExtension::CruxWakePointer() {
  return false;
}

}  // namespace ui
