/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/crux_mouse/crux_mouse_controller.h"

#include <algorithm>
#include <tuple>

#include "base/auto_reset.h"
#include "base/logging.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/browser_window/public/global_browser_collection.h"
#include "components/prefs/pref_service.h"
#include "crux/browser/ui/crux_mouse/crux_mouse_prefs.h"
#include "crux/browser/ui/crux_mouse/crux_mouse_suspend.h"
#include "ui/aura/env.h"
#include "ui/aura/window.h"
#include "ui/aura/window_tree_host.h"
#include "ui/aura/window_tree_host_platform.h"
#include "ui/events/event.h"
#include "ui/events/event_constants.h"
#include "ui/events/event_sink.h"
#include "ui/events/event_utils.h"
#include "ui/events/keycodes/dom/dom_key.h"
#include "ui/events/keycodes/keyboard_codes.h"
#include "ui/platform_window/extensions/wayland_extension.h"
#include "ui/platform_window/platform_window.h"

namespace crux_mouse {

namespace {

// How close a reported pointer location must be to one we warped to for it
// to count as ours rather than physical mouse motion.
constexpr float kOwnMotionTolerance = 0.75f;
constexpr size_t kRecentWarps = 8;
// ~60 ms at 120 Hz: longer than a compositor round trip, short enough that a
// rejected warp is barely visible.
constexpr int kMaxUnconfirmedTicks = 8;
// Our virtual-pointer button events must come back within this window.
constexpr base::TimeDelta kPendingButtonTimeout = base::Milliseconds(500);
// Ctrl/Alt/Shift are stripped from mouse events caused by Crux Mouse, so a
// Ctrl+Space click is a plain click (not Ctrl+click = "open in new tab").
constexpr base::TimeDelta kModifierStripTime = base::Milliseconds(400);
constexpr int kStrippedModifiers = ui::EF_CONTROL_DOWN | ui::EF_ALT_DOWN |
                                   ui::EF_SHIFT_DOWN | ui::EF_ALTGR_DOWN;
// ~250 ms for the compositor to hand pointer focus back after a wake.
constexpr int kMaxWakeTicks = 30;
// Fallback double-click detection.
constexpr base::TimeDelta kDoubleClickInterval = base::Milliseconds(500);
constexpr float kDoubleClickDistance = 4.f;

Key MapKey(ui::KeyboardCode code) {
  switch (code) {
    case ui::VKEY_UP:
      return Key::kUp;
    case ui::VKEY_DOWN:
      return Key::kDown;
    case ui::VKEY_LEFT:
      return Key::kLeft;
    case ui::VKEY_RIGHT:
      return Key::kRight;
    case ui::VKEY_SPACE:
      return Key::kSpace;
    case ui::VKEY_CONTROL:
    case ui::VKEY_LCONTROL:
    case ui::VKEY_RCONTROL:
      return Key::kControl;
    case ui::VKEY_MENU:
    case ui::VKEY_LMENU:
    case ui::VKEY_RMENU:
      return Key::kAlt;
    case ui::VKEY_SHIFT:
    case ui::VKEY_LSHIFT:
    case ui::VKEY_RSHIFT:
      return Key::kShift;
    case ui::VKEY_ESCAPE:
      return Key::kEscape;
    default:
      return Key::kOther;
  }
}

// Space is matched by its key value too: virtual keyboards (remappers,
// wtype) can upload keymaps whose keycodes map to unrelated key codes.
Key MapKeyEvent(const ui::KeyEvent& event) {
  if (event.GetDomKey() == ui::DomKey::FromCharacter(' ')) {
    return Key::kSpace;
  }
  return MapKey(event.key_code());
}

bool IsArrow(Key key) {
  return key == Key::kUp || key == Key::kDown || key == Key::kLeft ||
         key == Key::kRight;
}

PrefService* GetPrefs() {
  BrowserWindowInterface* browser =
      GlobalBrowserCollection::GetInstance()->GetLastActiveBrowser();
  Profile* profile = browser ? browser->GetProfile() : nullptr;
  return profile ? profile->GetPrefs() : nullptr;
}

ui::WaylandToplevelExtension* ToplevelExtension(aura::WindowTreeHost* host) {
  if (!host || !host->window()) {
    return nullptr;
  }
  auto* platform_host =
      aura::WindowTreeHostPlatform::GetHostForWindow(host->window());
  if (!platform_host || !platform_host->platform_window()) {
    return nullptr;
  }
  return ui::GetWaylandToplevelExtension(*platform_host->platform_window());
}

bool HostAlive(aura::WindowTreeHost* host) {
  if (!aura::Env::HasInstance()) {
    return false;
  }
  const auto& hosts = aura::Env::GetInstance()->window_tree_hosts();
  return std::find(hosts.begin(), hosts.end(), host) != hosts.end();
}

bool Near(const gfx::PointF& a, const gfx::PointF& b) {
  return (a - b).Length() <= kOwnMotionTolerance;
}

}  // namespace

CruxMouseController::CruxMouseController() {
  // Accessibility priority: Views menus register kSystem Env handlers when
  // they open (and same-priority handlers run newest first), so anything
  // lower would let an open menu eat Ctrl+Arrows/Space.
  aura::Env::GetInstance()->AddPreTargetHandler(
      this, ui::EventTarget::Priority::kAccessibility);
}

CruxMouseController::~CruxMouseController() {
  CancelGesture();
  if (aura::Env::HasInstance()) {
    aura::Env::GetInstance()->RemovePreTargetHandler(this);
  }
}

std::optional<CruxMouseController::Target>
CruxMouseController::FindFocusedTarget(ui::CruxPointerState* state) const {
  if (!aura::Env::HasInstance()) {
    return std::nullopt;
  }
  for (aura::WindowTreeHost* host :
       aura::Env::GetInstance()->window_tree_hosts()) {
    ui::WaylandToplevelExtension* extension = ToplevelExtension(host);
    if (extension && extension->GetCruxPointerState(state) &&
        state->keyboard_focused) {
      return Target{host, extension};
    }
  }
  *state = ui::CruxPointerState();
  return std::nullopt;
}

bool CruxMouseController::RefreshTarget(ui::CruxPointerState* state) {
  if (target_ && (!HostAlive(target_->host) ||
                  ToplevelExtension(target_->host) != target_->extension)) {
    target_.reset();
  }
  if (!target_) {
    target_ = FindFocusedTarget(state);
    return target_.has_value();
  }
  return target_->extension->GetCruxPointerState(state);
}

bool CruxMouseController::GestureActive() const {
  return keys_.moving() || keys_.left_held();
}

void CruxMouseController::OnKeyEvent(ui::KeyEvent* event) {
  const Key key = MapKeyEvent(*event);
  const Modifiers modifiers{.control = event->IsControlDown(),
                            .alt = event->IsAltDown(),
                            .shift = event->IsShiftDown()};
  const bool chord = IsChord(modifiers);
  if (!chord) {
    OnChordLost();
  }
  if (IsArrow(key) && modifiers.control && modifiers.alt) {
    // Ctrl+Arrows belong to Crux Mouse, so what they did before (word jumps
    // and selection, paragraph moves, tab reordering) moves to
    // Ctrl+Alt+Arrows: hand those on as Ctrl+Arrows.
    event->SetFlags(event->flags() & ~ui::EF_ALT_DOWN);
    return;
  }

  VLOG(1) << "key " << event->GetName() << " code=" << event->key_code()
          << " char=" << event->is_char() << " ctrl=" << modifiers.control
          << " alt=" << modifiers.alt << " shift=" << modifiers.shift
          << " repeat=" << event->is_repeat();
  if (event->is_char()) {
    // Never let a chorded Space type a character.
    if (key == Key::kSpace && chord && keys_.left_held()) {
      event->SetHandled();
      event->StopPropagation();
    }
    return;
  }
  if (key == Key::kOther) {
    return;
  }

  KeyResult result;
  ui::CruxPointerState state;
  if (event->type() == ui::EventType::kKeyPressed) {
    const bool relevant = (IsArrow(key) || key == Key::kSpace) && chord;
    if (!relevant && !GestureActive()) {
      return;  // Fast path: nothing of ours.
    }
    if (IsSuspended()) {
      CancelGesture();
      return;
    }
    PrefService* prefs = GetPrefs();
    if (!prefs || !prefs->GetBoolean(kEnabled)) {
      CancelGesture();
      return;
    }
    motion_settings_ = GetMotionSettings(*prefs);

    bool active = false;
    bool woke = false;
    if (relevant) {
      target_ = FindFocusedTarget(&state);
      if (target_ && state.keyboard_focused && !state.pointer_inside &&
          !GestureActive()) {
        // The compositor took pointer focus away (cursor hidden on a key
        // press, or not moved since the window opened): get it back.
        woke = target_->extension->CruxWakePointer();
      } else if (target_ && state.keyboard_focused && !event->is_repeat()) {
        // This key press hid the cursor (Hyprland's
        // cursor:hide_on_key_press) and warps don't show it again; motion
        // does.
        target_->extension->CruxWakePointer();
      }
      active = target_ && state.keyboard_focused &&
               (state.pointer_inside || woke || GestureActive());
      if (IsArrow(key) && !state.can_warp) {
        active = false;
      }
    }
    VLOG(1) << "relevant=" << relevant << " target=" << target_.has_value()
            << " kb=" << state.keyboard_focused
            << " ptr=" << state.pointer_inside << " warp=" << state.can_warp
            << " buttons=" << state.can_press_buttons << " woke=" << woke
            << " active=" << active;
    const bool was_moving = keys_.moving();
    result = keys_.OnKeyPressed(key, modifiers, event->is_repeat(), active);
    if (!was_moving && keys_.moving()) {
      hold_start_ = base::TimeTicks::Now();
      integrator_.Reset();
      cursor_.reset();
      last_observed_.reset();
      recent_warps_.clear();
      unconfirmed_ticks_ = 0;
      wake_ticks_ = 0;
      // A tap moves at least one pixel, however short it is. Without pointer
      // focus yet, the first tick that has it does that.
      if (state.pointer_inside) {
        pending_nudge_.reset();
        Nudge(keys_.direction(), state);
      } else {
        pending_nudge_ = keys_.direction();
      }
    }
  } else if (event->type() == ui::EventType::kKeyReleased) {
    if (!GestureActive() && key != Key::kSpace && !IsArrow(key)) {
      return;
    }
    result = keys_.OnKeyReleased(key, modifiers);
    if (result.release_left || result.click_right) {
      RefreshTarget(&state);
    }
  } else {
    return;
  }

  Apply(result, state);
  if (result.consume) {
    event->SetHandled();
    event->StopPropagation();
  }
  UpdateTimer();
}

void CruxMouseController::OnMouseEvent(ui::MouseEvent* event) {
  // Aura's synthesized moves carry no modifier state, so only real pointer
  // events can tell that Ctrl was let go (or Alt pressed).
  const bool real_pointer_event =
      !dispatching_fallback_ && !(event->flags() & ui::EF_IS_SYNTHESIZED) &&
      (event->type() == ui::EventType::kMouseMoved ||
       event->type() == ui::EventType::kMouseDragged ||
       event->type() == ui::EventType::kMousePressed ||
       event->type() == ui::EventType::kMouseReleased);
  if (real_pointer_event &&
      !IsChord({.control = event->IsControlDown(),
                .alt = event->IsAltDown()})) {
    OnChordLost();
  }
  const base::TimeTicks now = base::TimeTicks::Now();
  const bool left_changed =
      (event->type() == ui::EventType::kMousePressed ||
       event->type() == ui::EventType::kMouseReleased) &&
      (event->changed_button_flags() & ui::EF_LEFT_MOUSE_BUTTON);
  const bool right_changed =
      (event->type() == ui::EventType::kMousePressed ||
       event->type() == ui::EventType::kMouseReleased) &&
      (event->changed_button_flags() & ui::EF_RIGHT_MOUSE_BUTTON);
  bool matched_own_button = dispatching_fallback_;
  bool physical_button_event = false;
  if (left_changed && !dispatching_fallback_) {
    if (pending_left_events_ > 0 && now <= pending_left_deadline_) {
      --pending_left_events_;
      matched_own_button = true;
    } else {
      // Physical left button (or a virtual press echo misattributed after a
      // physical press): forget our hold and immediately balance any virtual
      // press so the compositor's virtual button can never stay stuck down.
      physical_button_event = true;
      pending_left_events_ = 0;
      if (keys_.left_held()) {
        keys_.OnPhysicalLeftButton();
      }
      if (left_via_compositor_) {
        left_via_compositor_ = false;
        if (ReleaseVirtualLeftButton() &&
            event->type() == ui::EventType::kMousePressed) {
          ++pending_left_events_;
          pending_left_deadline_ = now + kPendingButtonTimeout;
        }
      }
      UpdateTimer();
    }
  } else if (right_changed && !dispatching_fallback_) {
    if (pending_right_events_ > 0 && now <= pending_right_deadline_) {
      --pending_right_events_;
      matched_own_button = true;
    } else {
      pending_right_events_ = 0;
      physical_button_event = true;
    }
  }
  auto* target_window = static_cast<aura::Window*>(event->target());
  const bool on_active_target = target_ && HostAlive(target_->host) &&
                                target_window &&
                                target_window->GetHost() == target_->host;
  const bool is_move_or_drag = event->type() == ui::EventType::kMouseMoved ||
                               event->type() == ui::EventType::kMouseDragged;
  if (matched_own_button ||
      (on_active_target && !physical_button_event && is_move_or_drag &&
       (GestureActive() || now < modifier_strip_until_))) {
    event->SetFlags(event->flags() & ~kStrippedModifiers);
  }
}

void CruxMouseController::Apply(const KeyResult& result,
                                const ui::CruxPointerState& state) {
  if (result.release_left) {
    ReleaseLeft();
  }
  if (result.press_left) {
    PressLeft(state);
  }
  if (result.click_right) {
    ClickRight(state);
  }
}

void CruxMouseController::PressLeft(const ui::CruxPointerState& state) {
  const base::TimeTicks now = base::TimeTicks::Now();
  modifier_strip_until_ = now + kModifierStripTime;
  if (!target_) {
    return;
  }
  if (state.can_press_buttons &&
      target_->extension->CruxPointerButton(ui::EF_LEFT_MOUSE_BUTTON, true)) {
    left_via_compositor_ = true;
    ++pending_left_events_;
    pending_left_deadline_ = now + kPendingButtonTimeout;
    return;
  }
  left_via_compositor_ = false;
  DispatchFallback(ui::EventType::kMousePressed, ui::EF_LEFT_MOUSE_BUTTON,
                   state);
}

bool CruxMouseController::ReleaseVirtualLeftButton() {
  // The virtual pointer belongs to the connection, so any live toplevel can
  // release it; never leave the compositor with a stuck button.
  ui::WaylandToplevelExtension* extension =
      target_ && HostAlive(target_->host) ? target_->extension.get() : nullptr;
  if (!extension && aura::Env::HasInstance()) {
    for (aura::WindowTreeHost* host :
         aura::Env::GetInstance()->window_tree_hosts()) {
      if ((extension = ToplevelExtension(host))) {
        break;
      }
    }
  }
  return extension &&
         extension->CruxPointerButton(ui::EF_LEFT_MOUSE_BUTTON, false);
}

void CruxMouseController::ReleaseLeft() {
  const base::TimeTicks now = base::TimeTicks::Now();
  modifier_strip_until_ = now + kModifierStripTime;
  if (left_via_compositor_) {
    left_via_compositor_ = false;
    if (ReleaseVirtualLeftButton()) {
      ++pending_left_events_;
      pending_left_deadline_ = now + kPendingButtonTimeout;
    }
    return;
  }
  ui::CruxPointerState state;
  if (RefreshTarget(&state)) {
    DispatchFallback(ui::EventType::kMouseReleased, ui::EF_LEFT_MOUSE_BUTTON,
                     state);
  }
}

void CruxMouseController::ClickRight(const ui::CruxPointerState& state) {
  const base::TimeTicks now = base::TimeTicks::Now();
  modifier_strip_until_ = now + kModifierStripTime;
  if (!target_) {
    return;
  }
  if (state.can_press_buttons &&
      target_->extension->CruxPointerButton(ui::EF_RIGHT_MOUSE_BUTTON, true)) {
    const bool released = target_->extension->CruxPointerButton(
        ui::EF_RIGHT_MOUSE_BUTTON, false);
    pending_right_events_ += released ? 2 : 1;
    pending_right_deadline_ = now + kPendingButtonTimeout;
    return;
  }
  DispatchFallback(ui::EventType::kMousePressed, ui::EF_RIGHT_MOUSE_BUTTON,
                   state);
  DispatchFallback(ui::EventType::kMouseReleased, ui::EF_RIGHT_MOUSE_BUTTON,
                   state);
}

void CruxMouseController::DispatchFallback(ui::EventType type,
                                           int button,
                                           const ui::CruxPointerState& state) {
  // Synthetic events only reach the toplevel's own host, so only act inside
  // the toplevel surface (popups have hosts of their own).
  if (!target_ || !HostAlive(target_->host) || state.surfaces.empty() ||
      !state.pointer_inside || !state.surfaces[0].Contains(state.location)) {
    return;
  }
  aura::WindowTreeHost* host = target_->host;
  const float to_pixels =
      host->device_scale_factor() / std::max(state.wayland_per_dip, 0.01f);
  const gfx::PointF location = gfx::ScalePoint(state.location, to_pixels);
  ui::MouseEvent mouse(type, location, location, ui::EventTimeForNow(), button,
                       button);
  int click_count = 1;
  if (button == ui::EF_LEFT_MOUSE_BUTTON) {
    if (type == ui::EventType::kMousePressed) {
      fallback_last_count_ = fallback_clicks_.OnPress(
          base::TimeTicks::Now(), state.location, kDoubleClickInterval,
          kDoubleClickDistance);
    }
    click_count = std::max(fallback_last_count_, 1);
  } else if (type == ui::EventType::kMousePressed) {
    // Right-clicks must never increment or continue a left-click streak.
    fallback_clicks_.Reset();
  }
  mouse.SetClickCount(click_count);
  base::AutoReset<bool> dispatching(&dispatching_fallback_, true);
  std::ignore = host->GetEventSink()->OnEventFromSource(&mouse);
}

void CruxMouseController::UpdateTimer() {
  if (GestureActive() || pending_nudge_) {
    if (!timer_.IsRunning()) {
      last_tick_ = base::TimeTicks::Now();
      timer_.Start(FROM_HERE, kTickInterval, this,
                   &CruxMouseController::OnTick);
    }
  } else {
    timer_.Stop();
  }
}

void CruxMouseController::CancelGesture() {
  const KeyResult result = keys_.Cancel();
  if (result.release_left) {
    ReleaseLeft();
  }
  timer_.Stop();
  integrator_.Reset();
  cursor_.reset();
  last_observed_.reset();
  recent_warps_.clear();
  pending_nudge_.reset();
  wake_ticks_ = 0;
}

void CruxMouseController::OnChordLost() {
  if (!GestureActive()) {
    return;
  }
  VLOG(1) << "chord lost: drop";
  ui::CruxPointerState state;
  Apply(keys_.OnKeyReleased(Key::kControl, Modifiers()), state);
  UpdateTimer();
}

void CruxMouseController::OnTick() {
  PrefService* prefs = GetPrefs();
  if (!prefs || !prefs->GetBoolean(kEnabled)) {
    CancelGesture();
    return;
  }
  ui::CruxPointerState state;
  if (!RefreshTarget(&state) || !state.keyboard_focused) {
    // Focus lost: drop immediately.
    CancelGesture();
    return;
  }
  const base::TimeTicks now = base::TimeTicks::Now();
  const base::TimeDelta dt = now - last_tick_;
  last_tick_ = now;
  if (!state.pointer_inside) {
    // Still waiting for the compositor to answer a wake; past that, the
    // pointer really left the window.
    if (++wake_ticks_ > kMaxWakeTicks) {
      CancelGesture();
    }
    return;
  }
  wake_ticks_ = 0;
  if (pending_nudge_) {
    const gfx::Vector2dF direction = *pending_nudge_;
    pending_nudge_.reset();
    hold_start_ = now;
    integrator_.Reset();
    Nudge(direction, state);
    UpdateTimer();
    return;
  }
  if (!keys_.moving() || !state.can_warp) {
    return;
  }

  const gfx::PointF observed = state.location;
  if (!cursor_) {
    cursor_ = observed;
  } else {
    const bool confirmed =
        std::any_of(recent_warps_.begin(), recent_warps_.end(),
                    [&](const gfx::PointF& p) { return Near(observed, p); });
    unconfirmed_ticks_ = confirmed ? 0 : unconfirmed_ticks_ + 1;
    const bool ours =
        confirmed || (last_observed_ && Near(observed, *last_observed_) &&
                      unconfirmed_ticks_ < kMaxUnconfirmedTicks);
    if (!ours) {
      // Physical mouse moved: continue from there with a fresh remainder.
      integrator_.Reset();
      cursor_ = observed;
      recent_warps_.clear();
      unconfirmed_ticks_ = 0;
    }
  }
  last_observed_ = observed;

  const double speed = CursorSpeedForHold(motion_settings_, now - hold_start_);
  const gfx::Vector2d step = integrator_.Step(keys_.direction(), speed, dt);
  if (step.IsZero()) {
    return;
  }
  MoveBy(step, state);
}

void CruxMouseController::Nudge(const gfx::Vector2dF& direction,
                                const ui::CruxPointerState& state) {
  if (!target_ || !state.can_warp || !state.pointer_inside) {
    return;
  }
  const gfx::Vector2d step((direction.x() > 0) - (direction.x() < 0),
                           (direction.y() > 0) - (direction.y() < 0));
  if (step.IsZero()) {
    return;
  }
  cursor_ = state.location;
  last_observed_ = state.location;
  MoveBy(step, state);
}

void CruxMouseController::MoveBy(const gfx::Vector2d& step,
                                 const ui::CruxPointerState& state) {
  const gfx::PointF desired = *cursor_ + gfx::Vector2dF(step);
  const gfx::PointF clamped = ClampToSurfaces(*cursor_, desired, state.surfaces);
  if (clamped == *cursor_) {
    integrator_.Reset();  // Pinned against an edge.
    return;
  }
  const bool warped = target_->extension->CruxWarpPointer(clamped);
  if (VLOG_IS_ON(2)) {
    std::string rects;
    for (const gfx::RectF& r : state.surfaces) {
      rects += r.ToString() + " ";
    }
    VLOG(2) << "move observed=" << state.location.ToString()
            << " cursor=" << cursor_->ToString()
            << " clamped=" << clamped.ToString() << " warped=" << warped
            << " surfaces=" << rects;
  }
  if (warped) {
    cursor_ = clamped;
    recent_warps_.push_back(clamped);
    if (recent_warps_.size() > kRecentWarps) {
      recent_warps_.pop_front();
    }
  }
}

}  // namespace crux_mouse
