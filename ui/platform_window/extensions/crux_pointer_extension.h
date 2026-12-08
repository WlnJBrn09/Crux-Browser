/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_UI_PLATFORM_WINDOW_EXTENSIONS_CRUX_POINTER_EXTENSION_H_
#define CRUX_UI_PLATFORM_WINDOW_EXTENSIONS_CRUX_POINTER_EXTENSION_H_

#include <vector>

#include "ui/gfx/geometry/point_f.h"
#include "ui/gfx/geometry/rect_f.h"

namespace ui {

// Snapshot of the real pointer as seen by one Wayland toplevel "family" (the
// toplevel plus the popups/menus parented to it). All coordinates are in the
// toplevel surface's space, in Wayland logical pixels.
struct CruxPointerState {
  // Keyboard focus is on this toplevel or one of its popups.
  bool keyboard_focused = false;
  // The compositor reports pointer focus on a surface of this family and an
  // enter serial is available (required to warp).
  bool pointer_inside = false;
  // The compositor offers wp_pointer_warp_v1 / zwlr_virtual_pointer_v1.
  bool can_warp = false;
  bool can_press_buttons = false;
  gfx::PointF location;
  // Visible window geometry of the toplevel first, then of mapped popups.
  std::vector<gfx::RectF> surfaces;
  // Wayland logical pixels per DIP (Chromium's ui_scale).
  float wayland_per_dip = 1.f;
};

}  // namespace ui

// Injected into ui::WaylandToplevelExtension (see the patch to
// ui/platform_window/extensions/wayland_extension.h). Defaults return false
// (crux/chromium_src/ui/platform_window/extensions/wayland_extension.cc), so
// other implementers and tests keep compiling.
#define CRUX_WAYLAND_TOPLEVEL_EXTENSION_CRUX_POINTER                         \
  /* Fills `state` for this toplevel family. False if unsupported. */         \
  virtual bool GetCruxPointerState(::ui::CruxPointerState* state);            \
  /* Moves the real pointer to `location` (toplevel space). It must lie on a  \
   * surface of this family, which must have pointer focus. */                \
  virtual bool CruxWarpPointer(const ::gfx::PointF& location);                \
  /* Presses/releases a real button through the compositor. `button` is       \
   * ui::EF_LEFT_MOUSE_BUTTON or ui::EF_RIGHT_MOUSE_BUTTON. */                \
  virtual bool CruxPointerButton(int button, bool pressed);                  \
  /* Nudges the real pointer so the compositor shows it again and gives      \
   * pointer focus back to the surface under it. */                          \
  virtual bool CruxWakePointer();

#endif  // CRUX_UI_PLATFORM_WINDOW_EXTENSIONS_CRUX_POINTER_EXTENSION_H_
