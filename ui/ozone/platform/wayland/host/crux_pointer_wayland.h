/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_UI_OZONE_PLATFORM_WAYLAND_HOST_CRUX_POINTER_WAYLAND_H_
#define CRUX_UI_OZONE_PLATFORM_WAYLAND_HOST_CRUX_POINTER_WAYLAND_H_

// Hooks for Crux Mouse in Ozone/Wayland. Kept to forward declarations and
// macros because it is included from WaylandConnection's header; the classes
// live in crux_pointer_wayland_globals.h.

namespace ui {
class CruxPointerWarp;
class CruxVirtualPointer;
}  // namespace ui

#define CRUX_WAYLAND_CONNECTION_CRUX_POINTER_ACCESSORS                \
  ::ui::CruxPointerWarp* crux_pointer_warp() const {                   \
    return crux_pointer_warp_.get();                                   \
  }                                                                    \
  ::ui::CruxVirtualPointer* crux_virtual_pointer() const {             \
    return crux_virtual_pointer_.get();                                \
  }

#define CRUX_WAYLAND_CONNECTION_CRUX_POINTER_FRIENDS \
  friend class ::ui::CruxPointerWarp;                  \
  friend class ::ui::CruxVirtualPointer;

#define CRUX_WAYLAND_CONNECTION_CRUX_POINTER_MEMBERS              \
  std::unique_ptr<::ui::CruxPointerWarp> crux_pointer_warp_;       \
  std::unique_ptr<::ui::CruxVirtualPointer> crux_virtual_pointer_;

#define CRUX_WAYLAND_CONNECTION_REGISTER_CRUX_POINTER_GLOBALS         \
  RegisterGlobalObjectFactory(::ui::CruxPointerWarp::kInterfaceName,   \
                              &::ui::CruxPointerWarp::Instantiate);    \
  RegisterGlobalObjectFactory(::ui::CruxVirtualPointer::kInterfaceName, \
                              &::ui::CruxVirtualPointer::Instantiate);

#define CRUX_WAYLAND_TOPLEVEL_WINDOW_CRUX_POINTER_OVERRIDES            \
  bool GetCruxPointerState(::ui::CruxPointerState* state) override;     \
  bool CruxWarpPointer(const ::gfx::PointF& location) override;         \
  bool CruxPointerButton(int button, bool pressed) override;            \
  bool CruxWakePointer() override;

#endif  // CRUX_UI_OZONE_PLATFORM_WAYLAND_HOST_CRUX_POINTER_WAYLAND_H_
