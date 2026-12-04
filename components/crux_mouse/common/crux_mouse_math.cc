/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_mouse/common/crux_mouse_math.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <optional>

namespace crux_mouse {

double SmoothStep(double t) {
  t = std::clamp(t, 0.0, 1.0);
  return t * t * (3.0 - 2.0 * t);
}

namespace {

double ClampFinite(double value, double lo, double hi, double fallback) {
  if (!std::isfinite(value)) {
    return fallback;
  }
  return std::clamp(value, lo, hi);
}

}  // namespace

MotionSettings MotionSettings::Sanitized() const {
  MotionSettings s = *this;
  s.base_speed = ClampFinite(base_speed, kMinCursorSpeed, kMaxCursorSpeed,
                             kDefaultBaseSpeed);
  s.max_speed = ClampFinite(max_speed, kMinCursorSpeed, kMaxCursorSpeed,
                            kDefaultMaxSpeed);
  s.max_speed = std::max(s.max_speed, s.base_speed);
  return s;
}

double CursorSpeedForHold(const MotionSettings& settings,
                          base::TimeDelta held) {
  const MotionSettings s = settings.Sanitized();
  if (!s.acceleration_enabled || held <= base::TimeDelta()) {
    return s.base_speed;
  }
  const double t = held / kCursorRampDuration;
  return s.base_speed + (s.max_speed - s.base_speed) * SmoothStep(t);
}

gfx::Vector2dF DirectionFromArrows(bool up, bool down, bool left, bool right) {
  const float x = (right ? 1.f : 0.f) - (left ? 1.f : 0.f);
  const float y = (down ? 1.f : 0.f) - (up ? 1.f : 0.f);
  if (x != 0.f && y != 0.f) {
    const float k = static_cast<float>(1.0 / std::sqrt(2.0));
    return gfx::Vector2dF(x * k, y * k);
  }
  return gfx::Vector2dF(x, y);
}

void MotionIntegrator::Reset() {
  remainder_x_ = 0.0;
  remainder_y_ = 0.0;
}

gfx::Vector2d MotionIntegrator::Step(const gfx::Vector2dF& direction,
                                     double speed,
                                     base::TimeDelta dt) {
  dt = std::clamp(dt, base::TimeDelta(), kMaxTickDelta);
  if (!std::isfinite(speed) || speed <= 0.0) {
    return gfx::Vector2d();
  }
  const double seconds = dt.InSecondsF();
  remainder_x_ += direction.x() * speed * seconds;
  remainder_y_ += direction.y() * speed * seconds;
  const double whole_x = std::trunc(remainder_x_);
  const double whole_y = std::trunc(remainder_y_);
  remainder_x_ -= whole_x;
  remainder_y_ -= whole_y;
  return gfx::Vector2d(static_cast<int>(whole_x), static_cast<int>(whole_y));
}

namespace {

// Allowed coordinates are [x + inset, right - 1 - inset] so the cursor stays
// at least one whole pixel inside every outer edge.
std::optional<gfx::RectF> AllowedArea(const gfx::RectF& surface) {
  const float min_x = surface.x() + kEdgeInset;
  const float min_y = surface.y() + kEdgeInset;
  const float max_x = surface.right() - 1.f - kEdgeInset;
  const float max_y = surface.bottom() - 1.f - kEdgeInset;
  if (max_x < min_x || max_y < min_y) {
    return std::nullopt;  // Too small to hold the cursor safely.
  }
  return gfx::RectF(min_x, min_y, max_x - min_x, max_y - min_y);
}

bool InArea(const gfx::RectF& area, const gfx::PointF& p) {
  return p.x() >= area.x() && p.x() <= area.right() && p.y() >= area.y() &&
         p.y() <= area.bottom();
}

gfx::PointF ClampInto(const gfx::RectF& area, const gfx::PointF& p) {
  return gfx::PointF(std::clamp(p.x(), area.x(), area.right()),
                     std::clamp(p.y(), area.y(), area.bottom()));
}

}  // namespace

gfx::PointF ClampToSurfaces(const gfx::PointF& current,
                            const gfx::PointF& desired,
                            const std::vector<gfx::RectF>& surfaces) {
  std::vector<gfx::RectF> areas;
  for (const gfx::RectF& surface : surfaces) {
    if (auto area = AllowedArea(surface)) {
      areas.push_back(*area);
    }
  }
  for (const gfx::RectF& area : areas) {
    if (InArea(area, desired)) {
      return desired;
    }
  }
  // Stop at the edge of the surface the cursor is on.
  for (const gfx::RectF& area : areas) {
    if (InArea(area, current)) {
      return ClampInto(area, desired);
    }
  }
  // Cursor is outside every area (e.g. on a border): nearest allowed point.
  bool found = false;
  float best_distance = std::numeric_limits<float>::max();
  gfx::PointF best = current;
  for (const gfx::RectF& area : areas) {
    const gfx::PointF clamped = ClampInto(area, desired);
    const float distance = (clamped - desired).Length();
    if (!found || distance < best_distance) {
      found = true;
      best_distance = distance;
      best = clamped;
    }
  }
  return best;
}

bool* KeyStateMachine::ArrowFlag(Key key) {
  switch (key) {
    case Key::kUp:
      return &up_;
    case Key::kDown:
      return &down_;
    case Key::kLeft:
      return &left_;
    case Key::kRight:
      return &right_;
    default:
      return nullptr;
  }
}

bool IsChord(const Modifiers& modifiers) {
  return modifiers.control && !modifiers.alt;
}

void KeyStateMachine::ClearArrows() {
  up_ = down_ = left_ = right_ = false;
}

KeyResult KeyStateMachine::OnKeyPressed(Key key,
                                        const Modifiers& modifiers,
                                        bool is_repeat,
                                        bool active) {
  KeyResult result;
  if (key == Key::kEscape) {
    // Esc always drops a keyboard drag, but still reaches the page.
    if (left_held_) {
      left_held_ = false;
      result.release_left = true;
    }
    ClearArrows();
    return result;
  }

  const bool chord = IsChord(modifiers);
  if (bool* arrow = ArrowFlag(key)) {
    if (!active || !chord) {
      return result;
    }
    *arrow = true;
    result.consume = true;
    return result;
  }

  if (key == Key::kSpace) {
    if (!active || !chord) {
      return result;
    }
    result.consume = true;
    space_consumed_ = true;
    if (is_repeat) {
      return result;  // Key repeat neither re-presses nor re-clicks.
    }
    if (modifiers.shift) {
      if (!left_held_) {
        result.click_right = true;
      }
    } else if (!left_held_) {
      left_held_ = true;
      result.press_left = true;
    }
    return result;
  }
  return result;
}

KeyResult KeyStateMachine::OnKeyReleased(Key key, const Modifiers& modifiers) {
  KeyResult result;
  if (bool* arrow = ArrowFlag(key)) {
    if (*arrow) {
      *arrow = false;
      result.consume = true;
    }
    return result;
  }
  if (key == Key::kSpace) {
    result.consume = space_consumed_;
    space_consumed_ = false;
    if (left_held_) {
      left_held_ = false;
      result.release_left = true;
    }
    return result;
  }
  if (key == Key::kControl) {
    // Releasing Ctrl ends the gesture immediately. The modifier release itself
    // is never consumed.
    ClearArrows();
    if (left_held_) {
      left_held_ = false;
      result.release_left = true;
    }
  }
  return result;
}

KeyResult KeyStateMachine::Cancel() {
  KeyResult result;
  ClearArrows();
  space_consumed_ = false;
  if (left_held_) {
    left_held_ = false;
    result.release_left = true;
  }
  return result;
}

void KeyStateMachine::OnPhysicalLeftButton() {
  left_held_ = false;
}

int ClickCounter::OnPress(base::TimeTicks now,
                          const gfx::PointF& location,
                          base::TimeDelta max_interval,
                          float max_distance) {
  const bool continues = count_ > 0 && now - last_time_ <= max_interval &&
                         (location - last_location_).Length() <= max_distance;
  count_ = continues ? std::min(count_ + 1, 3) : 1;
  last_time_ = now;
  last_location_ = location;
  return count_;
}

ArrowScrollSettings ArrowScrollSettings::Sanitized() const {
  ArrowScrollSettings s = *this;
  s.base_speed = ClampFinite(base_speed, kMinArrowSpeed, kMaxArrowSpeed,
                             kDefaultArrowBaseSpeed);
  s.max_speed = ClampFinite(max_speed, kMinArrowSpeed, kMaxArrowSpeed,
                            kDefaultArrowMaxSpeed);
  s.max_speed = std::max(s.max_speed, s.base_speed);
  return s;
}

double ArrowScrollTracker::OnArrowKeyDown(int direction,
                                          bool is_repeat,
                                          base::TimeTicks now) {
  const bool new_hold = !is_repeat || direction != direction_ ||
                        last_keydown_.is_null() ||
                        now - last_keydown_ > kArrowHoldGap;
  if (new_hold) {
    direction_ = direction;
    hold_start_ = now;
  }
  last_keydown_ = now;
  if (!settings_.acceleration_enabled) {
    return settings_.base_speed;
  }
  const double t = (now - hold_start_) / kArrowRampDuration;
  return settings_.base_speed +
         (settings_.max_speed - settings_.base_speed) * SmoothStep(t);
}

void ArrowScrollTracker::OnArrowKeyUp(int direction) {
  if (direction != 0 && direction == direction_) {
    Reset();
  }
}

void ArrowScrollTracker::Reset() {
  direction_ = 0;
  hold_start_ = base::TimeTicks();
  last_keydown_ = base::TimeTicks();
}

}  // namespace crux_mouse
