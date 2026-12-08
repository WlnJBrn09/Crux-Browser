/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/ui/ozone/platform/wayland/host/crux_pointer_wayland.h"

#include <linux/input.h>
#include <pointer-warp-v1-client-protocol.h>
#include <wlr-virtual-pointer-unstable-v1-client-protocol.h>

#include <vector>

#include "base/check.h"
#include "base/logging.h"
#include "base/time/time.h"
#include "crux/ui/ozone/platform/wayland/host/crux_pointer_wayland_globals.h"
#include "ui/events/event_constants.h"
#include "ui/gfx/geometry/rect_conversions.h"
#include "ui/ozone/platform/wayland/host/wayland_connection.h"
#include "ui/ozone/platform/wayland/host/wayland_event_source.h"
#include "ui/ozone/platform/wayland/host/wayland_pointer.h"
#include "ui/ozone/platform/wayland/host/wayland_seat.h"
#include "ui/ozone/platform/wayland/host/wayland_surface.h"
#include "ui/ozone/platform/wayland/host/wayland_toplevel_window.h"
#include "ui/ozone/platform/wayland/host/wayland_window.h"
#include "ui/ozone/platform/wayland/host/wayland_window_manager.h"

namespace ui {

namespace {

constexpr uint32_t kWarpVersion = 1;
constexpr uint32_t kVirtualPointerVersion = 1;

uint32_t NowMs() {
  return static_cast<uint32_t>(
      (base::TimeTicks::Now() - base::TimeTicks()).InMilliseconds());
}

// Offset of `window`'s surface in `toplevel`'s surface space (Wayland DIP).
// WaylandPopup::GetBoundsInDIP() is already in toplevel coordinates (even for
// nested popups), so subtracting the toplevel's origin directly avoids
// double-counting intermediate popup origins.
gfx::Vector2dF OffsetInToplevel(WaylandWindow* window,
                                WaylandWindow* toplevel) {
  if (window == toplevel) {
    return gfx::Vector2dF();
  }
  return gfx::ScaleVector2d(
      window->GetBoundsInDIP().origin() - toplevel->GetBoundsInDIP().origin(),
      toplevel->applied_state().ui_scale);
}

// Visible window geometry of `window`, in its own surface space.
gfx::RectF GeometryInSurface(WaylandWindow* window) {
  const auto& state = window->applied_state();
  return gfx::RectF(
      gfx::PointF(window->GetWindowGeometryOriginInWaylandDIP(state)),
      gfx::SizeF(state.geometry_size_dip));
}

// The toplevel first, then its mapped popups/bubbles, newest last.
std::vector<WaylandWindow*> Family(WaylandToplevelWindow* toplevel,
                                   WaylandConnection* connection) {
  std::vector<WaylandWindow*> family = {toplevel};
  for (WaylandWindow* window : connection->window_manager()->GetAllWindows()) {
    if (window != toplevel && window->IsVisible() &&
        window->GetRootParentWindow() == toplevel) {
      family.push_back(window);
    }
  }
  return family;
}

bool InFamily(WaylandWindow* window, WaylandToplevelWindow* toplevel) {
  return window && window->GetRootParentWindow() == toplevel;
}

}  // namespace

// --- CruxPointerWarp ---------------------------------------------------------

// static
void CruxPointerWarp::Instantiate(WaylandConnection* connection,
                                  wl_registry* registry,
                                  uint32_t name,
                                  const std::string& interface,
                                  uint32_t version) {
  CHECK_EQ(interface, kInterfaceName);
  if (connection->crux_pointer_warp_ ||
      !wl::CanBind(interface, version, kWarpVersion, kWarpVersion)) {
    return;
  }
  auto* warp = static_cast<wp_pointer_warp_v1*>(wl_registry_bind(
      registry, name, &wp_pointer_warp_v1_interface, kWarpVersion));
  if (!warp) {
    LOG(ERROR) << "Failed to bind " << kInterfaceName;
    return;
  }
  connection->crux_pointer_warp_ = std::make_unique<CruxPointerWarp>(warp);
}

CruxPointerWarp::CruxPointerWarp(wp_pointer_warp_v1* warp) : warp_(warp) {}

CruxPointerWarp::~CruxPointerWarp() {
  wp_pointer_warp_v1_destroy(warp_.ExtractAsDangling());
}

void CruxPointerWarp::Warp(wl_surface* surface,
                           wl_pointer* pointer,
                           double x,
                           double y,
                           uint32_t enter_serial) {
  wp_pointer_warp_v1_warp_pointer(warp_, surface, pointer,
                                  wl_fixed_from_double(x),
                                  wl_fixed_from_double(y), enter_serial);
}

// --- CruxVirtualPointer ------------------------------------------------------

// static
void CruxVirtualPointer::Instantiate(WaylandConnection* connection,
                                     wl_registry* registry,
                                     uint32_t name,
                                     const std::string& interface,
                                     uint32_t version) {
  CHECK_EQ(interface, kInterfaceName);
  if (connection->crux_virtual_pointer_ ||
      !wl::CanBind(interface, version, kVirtualPointerVersion,
                   kVirtualPointerVersion)) {
    return;
  }
  auto* manager = static_cast<zwlr_virtual_pointer_manager_v1*>(
      wl_registry_bind(registry, name,
                       &zwlr_virtual_pointer_manager_v1_interface,
                       kVirtualPointerVersion));
  if (!manager) {
    LOG(ERROR) << "Failed to bind " << kInterfaceName;
    return;
  }
  connection->crux_virtual_pointer_ =
      std::make_unique<CruxVirtualPointer>(manager, connection);
}

CruxVirtualPointer::CruxVirtualPointer(
    zwlr_virtual_pointer_manager_v1* manager,
    WaylandConnection* connection)
    : manager_(manager), connection_(connection) {}

CruxVirtualPointer::~CruxVirtualPointer() {
  if (pointer_) {
    zwlr_virtual_pointer_v1_destroy(pointer_.ExtractAsDangling());
  }
  zwlr_virtual_pointer_manager_v1_destroy(manager_.ExtractAsDangling());
}

bool CruxVirtualPointer::EnsurePointer() {
  if (pointer_) {
    return true;
  }
  // Created lazily: the seat may be bound after the manager.
  WaylandSeat* seat = connection_->seat();
  if (!seat) {
    return false;
  }
  pointer_ = zwlr_virtual_pointer_manager_v1_create_virtual_pointer(
      manager_, seat->wl_object());
  return !!pointer_;
}

bool CruxVirtualPointer::Motion(double dx, double dy) {
  if (!EnsurePointer()) {
    return false;
  }
  zwlr_virtual_pointer_v1_motion(pointer_, NowMs(), wl_fixed_from_double(dx),
                                 wl_fixed_from_double(dy));
  zwlr_virtual_pointer_v1_frame(pointer_);
  return true;
}

bool CruxVirtualPointer::Button(uint32_t linux_button, bool pressed) {
  if (!EnsurePointer()) {
    return false;
  }
  zwlr_virtual_pointer_v1_button(pointer_, NowMs(), linux_button,
                                 pressed ? WL_POINTER_BUTTON_STATE_PRESSED
                                         : WL_POINTER_BUTTON_STATE_RELEASED);
  zwlr_virtual_pointer_v1_frame(pointer_);
  return true;
}

// --- WaylandToplevelWindow (WaylandToplevelExtension) ------------------------

bool WaylandToplevelWindow::GetCruxPointerState(CruxPointerState* state) {
  CHECK(state);
  *state = CruxPointerState();
  WaylandConnection* conn = connection();
  WaylandWindowManager* manager = conn->window_manager();

  state->keyboard_focused =
      InFamily(manager->GetCurrentKeyboardFocusedWindow(), this);
  state->can_warp = conn->crux_pointer_warp() && conn->seat() &&
                    conn->seat()->pointer();
  state->can_press_buttons = !!conn->crux_virtual_pointer();
  state->wayland_per_dip = applied_state().ui_scale;

  for (WaylandWindow* window : Family(this, conn)) {
    gfx::RectF rect = GeometryInSurface(window);
    rect.Offset(OffsetInToplevel(window, this));
    state->surfaces.push_back(rect);
  }

  WaylandWindow* pointer_window = manager->GetCurrentPointerFocusedWindow();
  if (InFamily(pointer_window, this) &&
      conn->serial_tracker().GetSerial(wl::SerialType::kMouseEnter)) {
    state->pointer_inside = true;
    state->location = conn->event_source()->GetPointerLocation() +
                      OffsetInToplevel(pointer_window, this);
  }
  return true;
}

bool WaylandToplevelWindow::CruxWarpPointer(const gfx::PointF& location) {
  WaylandConnection* conn = connection();
  if (!conn->crux_pointer_warp() || !conn->seat() || !conn->seat()->pointer()) {
    return false;
  }
  const auto serial =
      conn->serial_tracker().GetSerial(wl::SerialType::kMouseEnter);
  if (!serial || !InFamily(conn->window_manager()->GetCurrentPointerFocusedWindow(),
                           this)) {
    return false;
  }
  // Prefer the toplevel surface: compositors (Hyprland 0.56) reject warps
  // onto xdg_popup surfaces, while a toplevel-relative warp may land on a
  // popup that covers that spot. Popup surfaces are only used for the parts
  // that hang outside the toplevel.
  const std::vector<WaylandWindow*> family = Family(this, conn);
  for (WaylandWindow* window : family) {
    const gfx::Vector2dF offset = OffsetInToplevel(window, this);
    const gfx::PointF local = location - offset;
    if (!GeometryInSurface(window).Contains(local) || !window->root_surface()) {
      continue;
    }
    conn->crux_pointer_warp()->Warp(window->root_surface()->surface(),
                                    conn->seat()->pointer()->wl_object(),
                                    local.x(), local.y(), serial->value);
    conn->Flush();
    return true;
  }
  return false;
}

bool WaylandToplevelWindow::CruxPointerButton(int button, bool pressed) {
  WaylandConnection* conn = connection();
  if (!conn->crux_virtual_pointer()) {
    return false;
  }
  uint32_t linux_button = 0;
  if (button == EF_LEFT_MOUSE_BUTTON) {
    linux_button = BTN_LEFT;
  } else if (button == EF_RIGHT_MOUSE_BUTTON) {
    linux_button = BTN_RIGHT;
  } else {
    return false;
  }
  if (!conn->crux_virtual_pointer()->Button(linux_button, pressed)) {
    return false;
  }
  conn->Flush();
  return true;
}

bool WaylandToplevelWindow::CruxWakePointer() {
  WaylandConnection* conn = connection();
  // A compositor that hides the cursor on key presses (Hyprland's
  // cursor:hide_on_key_press) also takes pointer focus away, and warps need
  // it. Any pointer motion gives it back, so jiggle by a pixel and back.
  if (!conn->crux_virtual_pointer() ||
      !conn->crux_virtual_pointer()->Motion(1, 0) ||
      !conn->crux_virtual_pointer()->Motion(-1, 0)) {
    return false;
  }
  conn->Flush();
  return true;
}

}  // namespace ui
