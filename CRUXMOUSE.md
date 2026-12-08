# Crux Mouse — keyboard-driven real cursor

Crux Mouse moves the **real** compositor cursor with the keyboard and clicks
with real button events, so everything a hardware mouse can do — menus, popup
grabs, text selection, sliders, scrollbars, double-click — works from the
keyboard. It is built for Wayland (tested on Hyprland) and ships enabled by
default. Settings: `crux://settings/cruxMouse`.

## 1. Keys

| Keys | Action |
| --- | --- |
| `Ctrl+Arrows` | Move the cursor. Diagonals are normalized; speed ramps while held. |
| `Ctrl+Space` | Left button press; release `Space` to release. Double-tap double-clicks. |
| `Ctrl+Shift+Space` | Right-click (press + release). |
| `Ctrl+Space` + arrows | Drag. |

The chord is `Ctrl` without `Alt`.
Moved aside for Crux Mouse: what `Ctrl+Arrows` did before (word jumps, and
word selection with `Shift`, in text; paragraph moves; tab reordering) is on
`Ctrl+Alt+Arrows`, which Crux Mouse hands on as `Ctrl+Arrows`. The Command
Palette moved from `Ctrl+Space` to `Ctrl+Alt+Space`.

A drag drops immediately when `Space` or `Ctrl` is released, `Alt` or `Esc` is
pressed, the window loses focus, or the pointer leaves the window family. A
button can never stick: releases are processed even when the window is no
longer active, and a lost chord is detected from the modifier flags of *any*
incoming event (key or pointer), not just key releases.

Plain `Up`/`Down` (no chord) accelerate page scrolling instead — see §4.3.

## 2. Architecture

| Layer | Code | Role |
| --- | --- | --- |
| Pure math & state | `components/crux_mouse/common/` | Speed ramps, direction, sub-pixel integration, surface clamping, key state machine, click counting, arrow-scroll tracker. No platform dependencies; unit-tested. |
| Controller | `browser/ui/crux_mouse/` | Process-wide `aura::Env` pre-target handler (accessibility priority, so open Views menus cannot eat the chord). Reads prefs, owns the tick timer, drives the platform layer. |
| Ozone / Wayland | `ui/ozone/platform/wayland/host/crux_pointer_wayland.cc` | Binds `wp_pointer_warp_v1` and `zwlr_virtual_pointer_manager_v1`; reports pointer state; warps and presses buttons. |
| Blink | `third_party/blink/renderer/core/crux/` | Accelerated arrow-key scrolling (§4.3). |

The controller only ever acts on the **Wayland toplevel family** — the window
plus its menus/popups — that has **both keyboard focus and pointer focus**.
Everywhere else the keys pass through untouched.

## 3. Isolation & safety

- **Activation:** a key press acts only when the focused toplevel family has
  keyboard focus *and* the pointer is inside it. Arrow movement additionally
  requires the compositor to support warps.
- **Waking the pointer:** the compositor may not have given Crux pointer focus
  even though the cursor sits over its window: Hyprland's
  `cursor:hide_on_key_press` withdraws it while typing, and a window that
  opened under a still cursor never receives it. On a Crux Mouse key press
  with keyboard focus but no pointer focus, the virtual pointer moves one
  pixel and back so the compositor re-enters the surface. The move starts once
  the enter arrives (up to ~0.25 s), and is dropped if it never does. With
  pointer focus, every fresh (non-repeat) Crux Mouse key press does the same
  jiggle anyway: that press hid the cursor, warps don't show it again, and
  pointer motion does.
- **Clamping:** every surface rect (toplevel + mapped popups, in toplevel
  surface space) is inset by **1 px** on all edges. The cursor is clamped to
  the union: it stops at the edge of the surface it is on, so Hyprland
  `follow_mouse` never fires on a neighbouring window.
- **Stall protection:** a single movement tick integrates at most 50 ms, so a
  stalled UI thread cannot turn into a large jump.
- **Cancellation:** focus loss, pointer leaving, `Esc`, a lost chord, or
  disabling the pref all drop any held button and stop motion at once.

## 4. Behavior

### 4.1 Motion

- Protocol: `wp_pointer_warp_v1` — compositor-validated warps on Crux's own
  surfaces, using the current `wl_pointer` enter serial.
- Tick: ~120 Hz (8.333 ms). Velocity is integrated into whole-pixel steps with
  a double-precision sub-pixel remainder, so slow speeds still move smoothly.
- Speed: ramps from `base_speed` to `max_speed` over a 650 ms hold with a
  smoothstep ease-in/out. Defaults 300 → 1600 DIP/s; acceleration can be
  turned off (constant base speed). Opposite arrows cancel; perpendicular
  arrows give a unit diagonal (each axis 1/√2).
- A tap moves at least one pixel, however short.
- **Warp surface choice:** the toplevel surface is preferred — Hyprland
  rejects warps onto `xdg_popup` surfaces, while a toplevel-relative warp can
  still land on a popup covering that spot. Popup surfaces are only used for
  parts that hang outside the toplevel.
- **Rejected warps:** a warp is only trusted once the compositor reports the
  pointer near it (0.75 px tolerance against the last 8 warps). After ~60 ms
  of unconfirmed warps the controller resyncs to the reported location, so
  `cursor_` never drifts away from the real pointer.

### 4.2 Clicks & drag

- Buttons are real `zwlr_virtual_pointer_v1` events (`BTN_LEFT`/`BTN_RIGHT`),
  so menus, popup grabs, selection and double-click behave exactly like a
  hardware mouse. The compositor path gets click counts from Chromium itself.
- **Modifier stripping:** `Ctrl`/`Alt`/`Shift`/`AltGr` are stripped from mouse
  events caused by Crux Mouse (and for 400 ms after a click), so a
  `Ctrl+Space` click on a link is a plain click, not "open in new tab".
- **Drag:** hold `Space`, move with arrows, release `Space` to drop.
- **Release safety:** the virtual pointer belongs to the Wayland connection,
  so any live toplevel can release it — a destroyed window never leaves the
  compositor with a stuck button.

### 4.3 Accelerated arrow scrolling

Holding plain `Up`/`Down` on a page ramps the line-scroll step from
`crux.scroll.arrow_base_speed` (default 1.0× stock Chromium) to
`crux.scroll.arrow_max_speed` (default 4.5×) over a 1 s hold. A keydown
arriving more than 350 ms after the previous one starts a new hold (covers
missed keyups). Implemented in Blink via `ScopedArrowScroll` around the
keyboard default handler's line scrolls; settings arrive through
WebPreferences.

Left alone: text fields, `<select>`, ARIA widgets, and pages that
`preventDefault()` the arrow keys.

## 5. Physical mouse coexistence

The physical mouse always wins:

- Pointer motion that does not match a recent warp resyncs the cursor and
  resets the integrator remainder; motion continues from where the hardware
  put it.
- A physical left-button change that is not one of our pending virtual events
  (500 ms window) makes the controller forget its synthetic hold, so a later
  `Space` release does not send a second mouseup. If the compositor still
  thinks the virtual button is down, a balancing release is sent.

## 6. Settings

Profile prefs (registered in `crux_mouse_prefs.cc`, sanitized on read):

| Pref | Default | Range | Meaning |
| --- | --- | --- | --- |
| `crux.mouse.enabled` | `true` | — | Master switch. |
| `crux.mouse.acceleration_enabled` | `true` | — | Ramp while held vs constant speed. |
| `crux.mouse.base_speed` | 300 | 50–6000 DIP/s | Speed at the start of a hold. |
| `crux.mouse.max_speed` | 1600 | 50–6000 DIP/s | Speed after a full ramp (≥ base). |
| `crux.scroll.arrow_acceleration_enabled` | `true` | — | Arrow-scroll ramp on/off. |
| `crux.scroll.arrow_base_speed` | 1.0 | 0.25–10× | Scroll step at the start of a hold. |
| `crux.scroll.arrow_max_speed` | 4.5 | 0.25–10× | Scroll step after a full ramp (≥ base). |

## 7. Compositor requirements & fallback

- **Motion** needs `wp_pointer_warp_v1` (Hyprland ≥ 0.50 has it). Without it,
  arrow movement is inactive.
- **Clicks** need `zwlr_virtual_pointer_v1`. Without it, synthetic Aura mouse
  events are dispatched instead — these only reach the toplevel's own host,
  so the fallback acts only inside the toplevel surface (not popups), and
  double-clicks are detected locally (500 ms / 4 px).
- The optional Hyprland IPC fallback is not built: `wp_pointer_warp_v1`
  covers the supported compositors.
- Waking the pointer (§3) also needs `zwlr_virtual_pointer_v1`; without it
  the cursor must be moved by hand first after the compositor hides it, and
  stays invisible while Crux Mouse moves it.

## 8. Known limits

- **Wayland drag-and-drop** (HTML5 DnD, dragging a tab out of the strip) hands
  the pointer to the compositor, which rejects warps; those drags end where
  they started.
- **Hyprland popup warps:** warps go through the toplevel surface, so the part
  of a menu that hangs outside the window cannot be reached by keyboard.
- **Compositor-level chords:** anything bound at the compositor level to
  `Ctrl+Arrows`, `Ctrl+Space` or `Ctrl+Shift+Space` (e.g. a dictation toggle)
  swallows the key before Crux sees it and must be rebound. Non-consuming
  binds (Hyprland `bindn`) are fine.

## 9. Tests

`components/crux_mouse/common/crux_mouse_unittest.cc` (built into
`crux_defaults_unittests`) covers the speed ramp, diagonal normalization,
sub-pixel accumulation, clamping, the drag/click state machine, click
counting, settings sanitization and the arrow-scroll ramp.