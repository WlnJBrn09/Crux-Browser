/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_CRUX_ARROW_SCROLL_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_CRUX_ARROW_SCROLL_H_

#include "third_party/blink/renderer/core/core_export.h"
#include "ui/events/types/scroll_types.h"

namespace blink {

class KeyboardEvent;
class Node;

namespace arrow_scroll {

// Accelerated Up/Down arrow scrolling (CRUXMOUSE.md 4.3). All on the main
// thread; settings come from WebPreferences.
CORE_EXPORT void SetArrowScrollSettings(bool acceleration_enabled,
                                        double base_speed,
                                        double max_speed);

// While alive, line scrolls started by the keyboard default handler are
// scaled by the multiplier for `event` (1 when not applicable).
class CORE_EXPORT ScopedArrowScroll {
 public:
  ScopedArrowScroll(const KeyboardEvent& event,
                    const Node* focused_node,
                    ui::ScrollGranularity granularity);
  ScopedArrowScroll(const ScopedArrowScroll&) = delete;
  ScopedArrowScroll& operator=(const ScopedArrowScroll&) = delete;
  ~ScopedArrowScroll();
};

// Ends the current hold (keyup of Up/Down).
CORE_EXPORT void OnArrowKeyUp(int key_code);

// Multiplier for the line scroll in progress (1 outside ScopedArrowScroll).
CORE_EXPORT float CurrentArrowScrollMultiplier();

}  // namespace arrow_scroll
}  // namespace blink

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_CRUX_ARROW_SCROLL_H_
