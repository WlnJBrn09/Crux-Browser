/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_MOUSE_CRUX_MOUSE_CONTROLLER_H_
#define CRUX_BROWSER_UI_CRUX_MOUSE_CRUX_MOUSE_CONTROLLER_H_

#include <optional>

#include "base/containers/circular_deque.h"
#include "base/memory/raw_ptr.h"
#include "base/time/time.h"
#include "base/timer/timer.h"
#include "crux/components/crux_mouse/common/crux_mouse_math.h"
#include "ui/events/event_handler.h"
#include "ui/events/types/event_type.h"
#include "ui/gfx/geometry/point_f.h"
#include "ui/gfx/geometry/vector2d.h"
#include "ui/gfx/geometry/vector2d_f.h"

namespace aura {
class WindowTreeHost;
}

namespace ui {
struct CruxPointerState;
class WaylandToplevelExtension;
}

namespace crux_mouse {

// Keyboard-driven real cursor (CRUXMOUSE.md). A process-wide aura::Env
// pre-target handler, so it sees keys before web content, accelerators and
// Views menus in every Crux window. It only acts on the Wayland toplevel
// family that has both keyboard and pointer focus.
class CruxMouseController : public ui::EventHandler {
 public:
  CruxMouseController();
  CruxMouseController(const CruxMouseController&) = delete;
  CruxMouseController& operator=(const CruxMouseController&) = delete;
  ~CruxMouseController() override;

  // ui::EventHandler:
  void OnKeyEvent(ui::KeyEvent* event) override;
  void OnMouseEvent(ui::MouseEvent* event) override;

 private:
  struct Target {
    raw_ptr<aura::WindowTreeHost> host = nullptr;
    raw_ptr<ui::WaylandToplevelExtension> extension = nullptr;
  };

  // The toplevel whose family has keyboard focus, if any.
  std::optional<Target> FindFocusedTarget(ui::CruxPointerState* state) const;
  // Revalidates `target_` (hosts can be destroyed between ticks).
  bool RefreshTarget(ui::CruxPointerState* state);

  void Apply(const KeyResult& result, const ui::CruxPointerState& state);
  void PressLeft(const ui::CruxPointerState& state);
  void ReleaseLeft();
  // Sends a virtual left-button release through the active (or any live)
  // Wayland toplevel extension so the compositor can never stay stuck down.
  bool ReleaseVirtualLeftButton();
  void ClickRight(const ui::CruxPointerState& state);
  // Synthetic-event fallback when the compositor lacks a virtual pointer.
  void DispatchFallback(ui::EventType type,
                        int button,
                        const ui::CruxPointerState& state);

  void UpdateTimer();
  void OnTick();
  // Moves one pixel along `direction` (start of a hold).
  void Nudge(const gfx::Vector2dF& direction,
             const ui::CruxPointerState& state);
  // Warps `cursor_` by `step`, clamped to the family's surfaces.
  void MoveBy(const gfx::Vector2d& step, const ui::CruxPointerState& state);
  void CancelGesture();
  // Ctrl is no longer held or Alt joined it (seen in any event's modifier flags, which
  // also covers modifier changes that arrive without a key release).
  void OnChordLost();
  bool GestureActive() const;

  KeyStateMachine keys_;
  MotionIntegrator integrator_;
  ClickCounter fallback_clicks_;
  int fallback_last_count_ = 0;
  MotionSettings motion_settings_;
  base::RepeatingTimer timer_;
  base::TimeTicks hold_start_;
  base::TimeTicks last_tick_;

  std::optional<Target> target_;
  // Where we last asked the compositor to put the pointer, and the last
  // location it reported; anything else means the physical mouse moved.
  std::optional<gfx::PointF> cursor_;
  std::optional<gfx::PointF> last_observed_;
  base::circular_deque<gfx::PointF> recent_warps_;
  // Ticks since a warp was last confirmed by the compositor; warps it
  // rejects must not let `cursor_` drift away from the real pointer.
  int unconfirmed_ticks_ = 0;
  // Ticks spent waiting for pointer focus after CruxWakePointer().
  int wake_ticks_ = 0;
  // A press that arrived without pointer focus still owes its first pixel.
  std::optional<gfx::Vector2dF> pending_nudge_;

  // Left press came from the virtual pointer (vs. fallback events).
  bool left_via_compositor_ = false;
  // Left/right button changes we caused that have not come back yet, so
  // physical presses can be told apart (CRUXMOUSE.md "Physical Mouse
  // Coexistence") and modifier stripping stays scoped to our events.
  int pending_left_events_ = 0;
  base::TimeTicks pending_left_deadline_;
  int pending_right_events_ = 0;
  base::TimeTicks pending_right_deadline_;
  base::TimeTicks modifier_strip_until_;
  // Our own fallback events re-enter OnMouseEvent; they are not physical.
  bool dispatching_fallback_ = false;
};

}  // namespace crux_mouse

#endif  // CRUX_BROWSER_UI_CRUX_MOUSE_CRUX_MOUSE_CONTROLLER_H_
