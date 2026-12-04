/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <cmath>
#include <vector>

#include "crux/components/crux_mouse/common/crux_mouse_math.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_mouse {

namespace {

constexpr Modifiers kChord{.control = true, .alt = false, .shift = false};
constexpr Modifiers kChordShift{.control = true, .alt = false, .shift = true};
constexpr Modifiers kNone{};

}  // namespace

// --- Velocity curve -------------------------------------------------------

TEST(CruxMouseMotionTest, AccelerationOffIsConstantBaseSpeed) {
  MotionSettings s{.acceleration_enabled = false,
                   .base_speed = 300,
                   .max_speed = 1600};
  EXPECT_DOUBLE_EQ(CursorSpeedForHold(s, base::TimeDelta()), 300);
  EXPECT_DOUBLE_EQ(CursorSpeedForHold(s, base::Seconds(5)), 300);
}

TEST(CruxMouseMotionTest, AccelerationRampsFromBaseToMaxAndCaps) {
  MotionSettings s{.acceleration_enabled = true,
                   .base_speed = 300,
                   .max_speed = 1600};
  EXPECT_DOUBLE_EQ(CursorSpeedForHold(s, base::TimeDelta()), 300);
  const double mid = CursorSpeedForHold(s, kCursorRampDuration / 2);
  EXPECT_GT(mid, 300);
  EXPECT_LT(mid, 1600);
  EXPECT_NEAR(mid, 950, 1e-6);  // smoothstep(0.5) == 0.5
  EXPECT_DOUBLE_EQ(CursorSpeedForHold(s, kCursorRampDuration), 1600);
  EXPECT_DOUBLE_EQ(CursorSpeedForHold(s, base::Seconds(30)), 1600);

  // Monotonic ramp.
  double last = 0;
  for (int ms = 0; ms <= 1000; ms += 25) {
    const double v = CursorSpeedForHold(s, base::Milliseconds(ms));
    EXPECT_GE(v, last);
    last = v;
  }
}

TEST(CruxMouseMotionTest, SettingsAreSanitized) {
  MotionSettings s{.acceleration_enabled = true,
                   .base_speed = 900,
                   .max_speed = 100};  // Max below base.
  const MotionSettings clean = s.Sanitized();
  EXPECT_DOUBLE_EQ(clean.base_speed, 900);
  EXPECT_DOUBLE_EQ(clean.max_speed, 900);

  MotionSettings bad{.base_speed = NAN, .max_speed = 1e12};
  const MotionSettings fixed = bad.Sanitized();
  EXPECT_DOUBLE_EQ(fixed.base_speed, kDefaultBaseSpeed);
  EXPECT_DOUBLE_EQ(fixed.max_speed, kMaxCursorSpeed);
  EXPECT_DOUBLE_EQ(MotionSettings{.base_speed = -5}.Sanitized().base_speed,
                   kMinCursorSpeed);
}

TEST(CruxMouseMotionTest, DiagonalIsNormalized) {
  const gfx::Vector2dF right = DirectionFromArrows(false, false, false, true);
  EXPECT_FLOAT_EQ(right.Length(), 1.f);
  const gfx::Vector2dF diag = DirectionFromArrows(true, false, false, true);
  EXPECT_NEAR(diag.Length(), 1.f, 1e-6);
  EXPECT_NEAR(diag.x(), 1.0 / std::sqrt(2.0), 1e-6);
  EXPECT_NEAR(diag.y(), -1.0 / std::sqrt(2.0), 1e-6);
  // Opposite arrows cancel.
  EXPECT_TRUE(DirectionFromArrows(true, true, false, false).IsZero());
  const gfx::Vector2dF cancel_x = DirectionFromArrows(false, true, true, true);
  EXPECT_FLOAT_EQ(cancel_x.x(), 0.f);
  EXPECT_FLOAT_EQ(cancel_x.y(), 1.f);
}

TEST(CruxMouseMotionTest, SubPixelAccumulatorMovesAtSlowSpeeds) {
  MotionIntegrator integrator;
  // 60 DIP/s at 120 Hz is half a pixel per tick: no tick may be lost.
  int total = 0;
  for (int i = 0; i < 120; ++i) {
    total += integrator.Step(gfx::Vector2dF(1, 0), 60, kTickInterval).x();
  }
  EXPECT_NEAR(total, 60, 1);
  EXPECT_LT(std::abs(integrator.remainder_x()), 1.0);

  integrator.Reset();
  EXPECT_EQ(integrator.remainder_x(), 0.0);
  EXPECT_EQ(integrator.remainder_y(), 0.0);
}

TEST(CruxMouseMotionTest, AccumulatorHandlesNegativeAndStalls) {
  MotionIntegrator integrator;
  int total = 0;
  for (int i = 0; i < 120; ++i) {
    total += integrator.Step(gfx::Vector2dF(0, -1), 300, kTickInterval).y();
  }
  EXPECT_NEAR(total, -300, 1);
  // A stalled UI thread must not become a large jump.
  const gfx::Vector2d jump =
      integrator.Step(gfx::Vector2dF(1, 0), 1000, base::Seconds(3));
  EXPECT_LE(jump.x(), 1000 * kMaxTickDelta.InSecondsF() + 1);
  EXPECT_TRUE(
      integrator.Step(gfx::Vector2dF(1, 0), NAN, kTickInterval).IsZero());
}

// --- Clamping ---------------------------------------------------------------

TEST(CruxMouseClampTest, InsideIsUnchanged) {
  const std::vector<gfx::RectF> s = {gfx::RectF(0, 0, 800, 600)};
  EXPECT_EQ(ClampToSurfaces({10, 10}, {400, 300}, s), gfx::PointF(400, 300));
}

TEST(CruxMouseClampTest, OuterEdgesHaveOnePixelInset) {
  const std::vector<gfx::RectF> s = {gfx::RectF(0, 0, 800, 600)};
  EXPECT_EQ(ClampToSurfaces({10, 10}, {-50, -50}, s), gfx::PointF(1, 1));
  // width - 2, height - 2.
  EXPECT_EQ(ClampToSurfaces({10, 10}, {5000, 5000}, s),
            gfx::PointF(798, 598));
  EXPECT_EQ(ClampToSurfaces({10, 10}, {0, 300}, s), gfx::PointF(1, 300));
}

TEST(CruxMouseClampTest, MovesIntoPopupExtendingPastToplevel) {
  // A menu hanging 100 DIP past the right edge of the toplevel.
  const std::vector<gfx::RectF> s = {gfx::RectF(0, 0, 800, 600),
                                     gfx::RectF(700, 100, 200, 300)};
  // Point outside the toplevel but inside the popup is allowed.
  EXPECT_EQ(ClampToSurfaces({790, 200}, {850, 200}, s),
            gfx::PointF(850, 200));
  // Past the popup's own right edge: clamped to the popup, not lost.
  EXPECT_EQ(ClampToSurfaces({850, 200}, {990, 200}, s),
            gfx::PointF(898, 200));
  // Below the popup, outside the toplevel: nearest is the popup bottom.
  EXPECT_EQ(ClampToSurfaces({850, 390}, {850, 450}, s),
            gfx::PointF(850, 398));
}

TEST(CruxMouseClampTest, NoSurfacesMeansNoMovement) {
  EXPECT_EQ(ClampToSurfaces({5, 5}, {50, 50}, {}), gfx::PointF(5, 5));
  // Degenerate (too small) surfaces are ignored.
  EXPECT_EQ(ClampToSurfaces({5, 5}, {50, 50}, {gfx::RectF(0, 0, 2, 2)}),
            gfx::PointF(5, 5));
}

TEST(CruxMouseClampTest, NeverLeavesTheFamily) {
  // Only this toplevel family is passed in; a point over another window
  // (e.g. a second Crux window to the right) is pulled back inside.
  const std::vector<gfx::RectF> family = {gfx::RectF(0, 0, 800, 600)};
  const gfx::PointF p = ClampToSurfaces({799, 300}, {1200, 300}, family);
  EXPECT_LE(p.x(), 798);
}

// --- Key / drag state machine ----------------------------------------------

TEST(CruxMouseKeysTest, ArrowsNeedChordAndActivation) {
  KeyStateMachine m;
  EXPECT_FALSE(m.OnKeyPressed(Key::kRight, kNone, false, true).consume);
  EXPECT_FALSE(m.moving());
  // Pointer outside the window: not consumed, no movement.
  EXPECT_FALSE(m.OnKeyPressed(Key::kRight, kChord, false, false).consume);
  EXPECT_FALSE(m.moving());
  EXPECT_TRUE(m.OnKeyPressed(Key::kRight, kChord, false, true).consume);
  EXPECT_TRUE(m.moving());
  EXPECT_TRUE(m.OnKeyReleased(Key::kRight, kChord).consume);
  EXPECT_FALSE(m.moving());
}

TEST(CruxMouseKeysTest, CtrlAltIsLeftForMovedShortcuts) {
  // Ctrl+Alt+Space is the Command Palette and Ctrl+Alt+Arrows are the old
  // Ctrl+Arrows: neither is the Crux Mouse chord.
  KeyStateMachine m;
  const Modifiers ctrl_alt{.control = true, .alt = true};
  const KeyResult r = m.OnKeyPressed(Key::kSpace, ctrl_alt, false, true);
  EXPECT_FALSE(r.consume);
  EXPECT_FALSE(r.press_left);
  EXPECT_FALSE(m.OnKeyPressed(Key::kLeft, ctrl_alt, false, true).consume);
  EXPECT_FALSE(m.moving());
  EXPECT_FALSE(IsChord(ctrl_alt));
  EXPECT_TRUE(IsChord(kChord));
  EXPECT_TRUE(IsChord(kChordShift));
}

TEST(CruxMouseKeysTest, LeftClickPressAndRelease) {
  KeyStateMachine m;
  KeyResult r = m.OnKeyPressed(Key::kSpace, kChord, false, true);
  EXPECT_TRUE(r.consume);
  EXPECT_TRUE(r.press_left);
  EXPECT_TRUE(m.left_held());
  // Auto-repeat neither re-presses nor leaks to the page.
  r = m.OnKeyPressed(Key::kSpace, kChord, true, true);
  EXPECT_TRUE(r.consume);
  EXPECT_FALSE(r.press_left);
  r = m.OnKeyReleased(Key::kSpace, kChord);
  EXPECT_TRUE(r.consume);
  EXPECT_TRUE(r.release_left);
  EXPECT_FALSE(m.left_held());
}

TEST(CruxMouseKeysTest, RightClick) {
  KeyStateMachine m;
  KeyResult r = m.OnKeyPressed(Key::kSpace, kChordShift, false, true);
  EXPECT_TRUE(r.consume);
  EXPECT_TRUE(r.click_right);
  EXPECT_FALSE(r.press_left);
  EXPECT_FALSE(m.left_held());
  EXPECT_TRUE(m.OnKeyReleased(Key::kSpace, kChordShift).consume);
}

TEST(CruxMouseKeysTest, DragDropsOnReleasingSpaceOrCtrl) {
  for (Key drop : {Key::kSpace, Key::kControl}) {
    KeyStateMachine m;
    ASSERT_TRUE(m.OnKeyPressed(Key::kSpace, kChord, false, true).press_left);
    ASSERT_TRUE(m.OnKeyPressed(Key::kDown, kChord, false, true).consume);
    EXPECT_TRUE(m.moving());
    const KeyResult r = m.OnKeyReleased(drop, kChord);
    EXPECT_TRUE(r.release_left) << static_cast<int>(drop);
    EXPECT_FALSE(m.left_held());
    if (drop != Key::kSpace) {
      EXPECT_FALSE(m.moving());
      EXPECT_FALSE(r.consume);  // Modifier releases always propagate.
    }
  }
}

TEST(CruxMouseKeysTest, EscFocusLossAndPointerLeaveDrop) {
  {
    KeyStateMachine m;
    m.OnKeyPressed(Key::kSpace, kChord, false, true);
    const KeyResult r = m.OnKeyPressed(Key::kEscape, kChord, false, true);
    EXPECT_TRUE(r.release_left);
    EXPECT_FALSE(r.consume);  // The page still sees Esc.
  }
  {
    KeyStateMachine m;
    m.OnKeyPressed(Key::kSpace, kChord, false, true);
    m.OnKeyPressed(Key::kLeft, kChord, false, true);
    const KeyResult r = m.Cancel();
    EXPECT_TRUE(r.release_left);
    EXPECT_FALSE(m.moving());
    EXPECT_FALSE(m.Cancel().release_left);  // Idempotent.
  }
}

TEST(CruxMouseKeysTest, ReleaseRunsEvenWhenInactive) {
  // Pointer leaves mid-drag: presses are ignored but the drop still happens.
  KeyStateMachine m;
  m.OnKeyPressed(Key::kSpace, kChord, false, true);
  EXPECT_FALSE(m.OnKeyPressed(Key::kSpace, kChord, false, false).press_left);
  EXPECT_TRUE(m.OnKeyReleased(Key::kSpace, kChord).release_left);
}

TEST(CruxMouseKeysTest, CancelClearsConsumedSpaceState) {
  KeyStateMachine m;
  ASSERT_TRUE(m.OnKeyPressed(Key::kSpace, kChord, false, true).consume);
  const KeyResult cancelled = m.Cancel();
  EXPECT_TRUE(cancelled.release_left);
  // A subsequent plain Space release must not be swallowed after cancellation.
  EXPECT_FALSE(m.OnKeyReleased(Key::kSpace, kNone).consume);
}

TEST(CruxMouseKeysTest, PhysicalButtonClearsSyntheticHold) {
  KeyStateMachine m;
  m.OnKeyPressed(Key::kSpace, kChord, false, true);
  m.OnPhysicalLeftButton();
  EXPECT_FALSE(m.left_held());
  // No duplicate mouseup when Space is released afterwards.
  EXPECT_FALSE(m.OnKeyReleased(Key::kSpace, kChord).release_left);
}

TEST(CruxMouseKeysTest, NoDoublePressWhileHeld) {
  KeyStateMachine m;
  EXPECT_TRUE(m.OnKeyPressed(Key::kSpace, kChord, false, true).press_left);
  // A second non-repeat press (missed release) must not press again.
  EXPECT_FALSE(m.OnKeyPressed(Key::kSpace, kChord, false, true).press_left);
  // Nor right-click while the left button is down.
  EXPECT_FALSE(m.OnKeyPressed(Key::kSpace, kChordShift, false, true)
                   .click_right);
}

// --- Click counting ----------------------------------------------------------

TEST(CruxMouseClickTest, DoubleAndTripleClick) {
  ClickCounter c;
  const base::TimeTicks t0 = base::TimeTicks() + base::Seconds(10);
  const auto interval = base::Milliseconds(500);
  EXPECT_EQ(c.OnPress(t0, {10, 10}, interval, 4), 1);
  EXPECT_EQ(c.OnPress(t0 + base::Milliseconds(200), {11, 10}, interval, 4), 2);
  EXPECT_EQ(c.OnPress(t0 + base::Milliseconds(400), {11, 11}, interval, 4), 3);
  EXPECT_EQ(c.OnPress(t0 + base::Milliseconds(600), {11, 11}, interval, 4), 3);
}

TEST(CruxMouseClickTest, TooSlowOrTooFarResets) {
  ClickCounter c;
  const base::TimeTicks t0 = base::TimeTicks() + base::Seconds(10);
  const auto interval = base::Milliseconds(500);
  c.OnPress(t0, {10, 10}, interval, 4);
  EXPECT_EQ(c.OnPress(t0 + base::Milliseconds(700), {10, 10}, interval, 4), 1);
  EXPECT_EQ(c.OnPress(t0 + base::Milliseconds(800), {30, 10}, interval, 4), 1);
}

// --- Arrow-key scrolling -------------------------------------------------------

TEST(CruxArrowScrollTest, RampsWhileHeldAndResetsOnRelease) {
  ArrowScrollTracker t;
  t.set_settings({.acceleration_enabled = true,
                  .base_speed = 1.0,
                  .max_speed = 4.5});
  base::TimeTicks now = base::TimeTicks() + base::Seconds(1);
  EXPECT_DOUBLE_EQ(t.OnArrowKeyDown(1, false, now), 1.0);
  double last = 1.0;
  for (int i = 1; i <= 40; ++i) {  // ~33 ms auto-repeat
    now += base::Milliseconds(33);
    const double m = t.OnArrowKeyDown(1, true, now);
    EXPECT_GE(m, last);
    last = m;
  }
  EXPECT_DOUBLE_EQ(last, 4.5);
  t.Reset();
  now += base::Milliseconds(33);
  EXPECT_DOUBLE_EQ(t.OnArrowKeyDown(1, true, now), 1.0);
}

TEST(CruxArrowScrollTest, ReversalAndGapsRestartTheRamp) {
  ArrowScrollTracker t;
  base::TimeTicks now = base::TimeTicks() + base::Seconds(1);
  t.OnArrowKeyDown(1, false, now);
  now += base::Milliseconds(900);
  for (int i = 0; i < 30; ++i) {
    now += base::Milliseconds(33);
    t.OnArrowKeyDown(1, true, now);
  }
  EXPECT_GT(t.OnArrowKeyDown(1, true, now), 2.0);
  // Reverse direction.
  now += base::Milliseconds(33);
  EXPECT_DOUBLE_EQ(t.OnArrowKeyDown(-1, true, now), kDefaultArrowBaseSpeed);
  // A long gap between keydowns (missed keyup) restarts too.
  now += base::Seconds(2);
  EXPECT_DOUBLE_EQ(t.OnArrowKeyDown(-1, true, now), kDefaultArrowBaseSpeed);
}

TEST(CruxArrowScrollTest, AccelerationOffUsesBaseSpeed) {
  ArrowScrollTracker t;
  t.set_settings({.acceleration_enabled = false,
                  .base_speed = 2.0,
                  .max_speed = 9.0});
  base::TimeTicks now = base::TimeTicks() + base::Seconds(1);
  t.OnArrowKeyDown(1, false, now);
  now += base::Seconds(5);
  EXPECT_DOUBLE_EQ(t.OnArrowKeyDown(1, true, now), 2.0);
}

TEST(CruxArrowScrollTest, ReleasingOtherArrowDoesNotResetActiveHold) {
  ArrowScrollTracker t;
  t.set_settings({.acceleration_enabled = true,
                  .base_speed = 1.0,
                  .max_speed = 4.5});
  base::TimeTicks now = base::TimeTicks() + base::Seconds(1);
  // Hold Up, then switch to holding Down, then release Up.
  t.OnArrowKeyDown(-1, false, now);
  now += base::Milliseconds(33);
  t.OnArrowKeyDown(1, false, now);
  for (int i = 0; i < 20; ++i) {
    now += base::Milliseconds(33);
    t.OnArrowKeyDown(1, true, now);
  }
  const double before = t.OnArrowKeyDown(1, true, now);
  EXPECT_GT(before, 2.0);
  // Releasing Up must not reset the active Down ramp.
  t.OnArrowKeyUp(-1);
  now += base::Milliseconds(33);
  EXPECT_GE(t.OnArrowKeyDown(1, true, now), before);
  // Releasing Down resets the ramp.
  t.OnArrowKeyUp(1);
  now += base::Milliseconds(33);
  EXPECT_DOUBLE_EQ(t.OnArrowKeyDown(1, true, now), 1.0);
}

TEST(CruxArrowScrollTest, SettingsAreSanitized) {
  ArrowScrollTracker t;
  t.set_settings({.base_speed = 50, .max_speed = -1});
  EXPECT_DOUBLE_EQ(t.settings().base_speed, kMaxArrowSpeed);
  EXPECT_DOUBLE_EQ(t.settings().max_speed, kMaxArrowSpeed);
}

}  // namespace crux_mouse
