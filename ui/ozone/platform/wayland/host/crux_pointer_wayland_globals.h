/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_UI_OZONE_PLATFORM_WAYLAND_HOST_CRUX_POINTER_WAYLAND_GLOBALS_H_
#define CRUX_UI_OZONE_PLATFORM_WAYLAND_HOST_CRUX_POINTER_WAYLAND_GLOBALS_H_

#include <cstdint>
#include <string>

#include "base/memory/raw_ptr.h"
#include "ui/ozone/platform/wayland/common/wayland_object.h"

struct wl_pointer;
struct wl_surface;
struct wp_pointer_warp_v1;
struct zwlr_virtual_pointer_manager_v1;
struct zwlr_virtual_pointer_v1;

namespace ui {

class WaylandConnection;

// Wraps wp_pointer_warp_v1 (moves the real pointer on our own surfaces).
class CruxPointerWarp : public wl::GlobalObjectRegistrar<CruxPointerWarp> {
 public:
  static constexpr char kInterfaceName[] = "wp_pointer_warp_v1";

  static void Instantiate(WaylandConnection* connection,
                          wl_registry* registry,
                          uint32_t name,
                          const std::string& interface,
                          uint32_t version);

  explicit CruxPointerWarp(wp_pointer_warp_v1* warp);
  CruxPointerWarp(const CruxPointerWarp&) = delete;
  CruxPointerWarp& operator=(const CruxPointerWarp&) = delete;
  ~CruxPointerWarp();

  void Warp(wl_surface* surface,
            wl_pointer* pointer,
            double x,
            double y,
            uint32_t enter_serial);

 private:
  raw_ptr<wp_pointer_warp_v1> warp_;
};

// Wraps zwlr_virtual_pointer_manager_v1 and one virtual pointer on our seat,
// used to press real buttons (so grabs, DnD serials and click counting behave
// exactly like a hardware mouse).
class CruxVirtualPointer
    : public wl::GlobalObjectRegistrar<CruxVirtualPointer> {
 public:
  static constexpr char kInterfaceName[] = "zwlr_virtual_pointer_manager_v1";

  static void Instantiate(WaylandConnection* connection,
                          wl_registry* registry,
                          uint32_t name,
                          const std::string& interface,
                          uint32_t version);

  CruxVirtualPointer(zwlr_virtual_pointer_manager_v1* manager,
                     WaylandConnection* connection);
  CruxVirtualPointer(const CruxVirtualPointer&) = delete;
  CruxVirtualPointer& operator=(const CruxVirtualPointer&) = delete;
  ~CruxVirtualPointer();

  // `linux_button` is BTN_LEFT / BTN_RIGHT.
  bool Button(uint32_t linux_button, bool pressed);
  // Relative motion, in compositor logical pixels.
  bool Motion(double dx, double dy);

 private:
  bool EnsurePointer();

  raw_ptr<zwlr_virtual_pointer_manager_v1> manager_;
  raw_ptr<zwlr_virtual_pointer_v1> pointer_ = nullptr;
  raw_ptr<WaylandConnection> connection_;
};

}  // namespace ui

#endif  // CRUX_UI_OZONE_PLATFORM_WAYLAND_HOST_CRUX_POINTER_WAYLAND_GLOBALS_H_
