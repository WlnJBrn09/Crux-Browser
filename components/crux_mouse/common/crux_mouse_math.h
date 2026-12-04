/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_MOUSE_COMMON_CRUX_MOUSE_MATH_H_
#define CRUX_COMPONENTS_CRUX_MOUSE_COMMON_CRUX_MOUSE_MATH_H_

#include <vector>

#include "base/time/time.h"
#include "ui/gfx/geometry/point_f.h"
#include "ui/gfx/geometry/rect_f.h"
#include "ui/gfx/geometry/vector2d.h"
#include "ui/gfx/geometry/vector2d_f.h"

// Pure math and state for Crux Mouse (keyboard-driven real cursor) and Crux
// accelerated arrow-key scrolling. No platform or browser dependencies, so it
// is shared by the browser, Blink and unit tests. See CRUXMOUSE.md.
namespace crux_mouse {

// Cursor speeds are DIP per second.
inline constexpr double kDefaultBaseSpeed = 300.0;
inline constexpr double kDefaultMaxSpeed = 1600.0;
inline constexpr double kMinCursorSpeed = 50.0;
inline constexpr double kMaxCursorSpeed = 6000.0;
// Hold time over which the cursor ramps from base to max speed.
inline constexpr base::TimeDelta kCursorRampDuration = base::Milliseconds(650);
// Movement tick (~120 Hz).
inline constexpr base::TimeDelta kTickInterval = base::Microseconds(8333);
// The longest step a single tick may integrate; protects against a stalled
// UI thread turning into a large jump.
inline constexpr base::TimeDelta kMaxTickDelta = base::Milliseconds(50);
// Outer edges of every surface are inset by this much so the cursor never
// lands on a neighbouring window (Hyprland `follow_mouse`).
inline constexpr float kEdgeInset = 1.0f;

// Arrow-key scrolling multipliers (1.0 = stock Chromium line step).
inline constexpr double kDefaultArrowBaseSpeed = 1.0;
inline constexpr double kDefaultArrowMaxSpeed = 4.5;
inline constexpr double kMinArrowSpeed = 0.25;
inline constexpr double kMaxArrowSpeed = 10.0;
inline constexpr base::TimeDelta kArrowRampDuration = base::Milliseconds(1000);
// A keydown arriving later than this after the previous one starts a new hold
// (covers missed keyups, e.g. focus moving to another window).
inline constexpr base::TimeDelta kArrowHoldGap = base::Milliseconds(350);

// Smoothstep ease-in/out on [0, 1].
double SmoothStep(double t);

struct MotionSettings {
  bool acceleration_enabled = true;
  double base_speed = kDefaultBaseSpeed;
  double max_speed = kDefaultMaxSpeed;

  // Clamps speeds into range and guarantees max_speed >= base_speed.
  MotionSettings Sanitized() const;
};

// Cursor speed after holding an arrow for `held`.
double CursorSpeedForHold(const MotionSettings& settings,
                          base::TimeDelta held);

// Unit direction from held arrows. Opposite arrows cancel; two perpendicular
// arrows give a diagonal of length 1 (each axis 1/sqrt(2)).
gfx::Vector2dF DirectionFromArrows(bool up, bool down, bool left, bool right);

// Integrates velocity into whole-pixel steps, carrying the fractional part in
// double precision so slow speeds still move smoothly.
class MotionIntegrator {
 public:
  void Reset();
  gfx::Vector2d Step(const gfx::Vector2dF& direction,
                     double speed,
                     base::TimeDelta dt);
  double remainder_x() const { return remainder_x_; }
  double remainder_y() const { return remainder_y_; }

 private:
  double remainder_x_ = 0.0;
  double remainder_y_ = 0.0;
};

// Moves `desired` into the union of `surfaces` (each inset by kEdgeInset).
// Returns `desired` if it is inside one; otherwise clamps it to the surface
// holding `current` (the cursor stops at that edge), or to the nearest one.
// With no usable surface it returns `current` (no movement).
gfx::PointF ClampToSurfaces(const gfx::PointF& current,
                            const gfx::PointF& desired,
                            const std::vector<gfx::RectF>& surfaces);

// Keys Crux Mouse cares about.
enum class Key {
  kUp,
  kDown,
  kLeft,
  kRight,
  kSpace,
  kControl,
  kAlt,
  kShift,
  kEscape,
  kOther,
};

struct Modifiers {
  bool control = false;
  bool alt = false;
  bool shift = false;
};

// The Crux Mouse chord is Ctrl without Alt. Ctrl+Alt+Arrows are handed on as
// plain Ctrl+Arrows (word jumps, tab reordering), so Alt is never part of it.
bool IsChord(const Modifiers& modifiers);

// What the controller must do in response to an input.
struct KeyResult {
  // Stop the key event from reaching web content, accelerators and widgets.
  bool consume = false;
  bool press_left = false;
  bool release_left = false;
  bool click_right = false;
};

// Keyboard state machine for cursor movement and clicking. `active` says
// whether this window may act (enabled, focused, pointer inside); presses are
// ignored when inactive, but releases always run so a button can never stick.
class KeyStateMachine {
 public:
  KeyResult OnKeyPressed(Key key,
                         const Modifiers& modifiers,
                         bool is_repeat,
                         bool active);
  KeyResult OnKeyReleased(Key key, const Modifiers& modifiers);
  // Focus loss, pointer leaving the window, or Crux Mouse being disabled.
  KeyResult Cancel();
  // The physical left button changed state: forget a synthetic hold so it is
  // not released twice.
  void OnPhysicalLeftButton();

  bool left_held() const { return left_held_; }
  bool moving() const { return up_ || down_ || left_ || right_; }
  gfx::Vector2dF direction() const {
    return DirectionFromArrows(up_, down_, left_, right_);
  }

 private:
  bool* ArrowFlag(Key key);
  void ClearArrows();

  bool up_ = false;
  bool down_ = false;
  bool left_ = false;
  bool right_ = false;
  bool left_held_ = false;
  // Space press was consumed, so its release must be consumed too.
  bool space_consumed_ = false;
};

// Counts consecutive clicks (for the synthetic-event fallback; the compositor
// path gets click counts from Chromium itself).
class ClickCounter {
 public:
  int OnPress(base::TimeTicks now,
              const gfx::PointF& location,
              base::TimeDelta max_interval,
              float max_distance);
  void Reset() { count_ = 0; }

 private:
  int count_ = 0;
  base::TimeTicks last_time_;
  gfx::PointF last_location_;
};

struct ArrowScrollSettings {
  bool acceleration_enabled = true;
  double base_speed = kDefaultArrowBaseSpeed;
  double max_speed = kDefaultArrowMaxSpeed;

  ArrowScrollSettings Sanitized() const;
};

// Tracks a held Up/Down arrow and returns the scroll-step multiplier.
class ArrowScrollTracker {
 public:
  void set_settings(const ArrowScrollSettings& settings) {
    settings_ = settings.Sanitized();
  }
  const ArrowScrollSettings& settings() const { return settings_; }

  // `direction` is -1 for Up and +1 for Down.
  double OnArrowKeyDown(int direction, bool is_repeat, base::TimeTicks now);
  // Resets the ramp only when `direction` matches the currently tracked hold.
  void OnArrowKeyUp(int direction);
  void Reset();

 private:
  ArrowScrollSettings settings_;
  int direction_ = 0;
  base::TimeTicks hold_start_;
  base::TimeTicks last_keydown_;
};

}  // namespace crux_mouse

#endif  // CRUX_COMPONENTS_CRUX_MOUSE_COMMON_CRUX_MOUSE_MATH_H_
