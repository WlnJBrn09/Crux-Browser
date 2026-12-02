/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/third_party/blink/renderer/core/crux/crux_arrow_scroll.h"

#include "base/time/time.h"
#include "crux/components/crux_mouse/common/crux_mouse_math.h"
#include "third_party/blink/public/common/input/web_input_event.h"
#include "third_party/blink/renderer/core/dom/element.h"
#include "third_party/blink/renderer/core/dom/node.h"
#include "third_party/blink/renderer/core/editing/editing_utilities.h"
#include "third_party/blink/renderer/core/events/keyboard_event.h"
#include "third_party/blink/renderer/core/html/forms/html_input_element.h"
#include "third_party/blink/renderer/core/html/forms/html_select_element.h"
#include "third_party/blink/renderer/core/html/forms/html_text_area_element.h"
#include "third_party/blink/renderer/core/html_names.h"
#include "third_party/blink/renderer/platform/wtf/text/atomic_string.h"
#include "third_party/blink/renderer/platform/keyboard_codes.h"

namespace blink::arrow_scroll {

namespace {

::crux_mouse::ArrowScrollTracker& Tracker() {
  static ::crux_mouse::ArrowScrollTracker tracker;
  return tracker;
}

float g_multiplier = 1.f;
int g_scope_depth = 0;

// Roles whose widgets own the arrow keys (CRUXMOUSE.md "Editable /
// Interactive Control Bypass").
bool HasArrowOwningRole(const Element& element) {
  const AtomicString& role = element.FastGetAttribute(html_names::kRoleAttr);
  if (role.empty()) {
    return false;
  }
  static constexpr const char* kRoles[] = {
      "textbox", "searchbox", "combobox", "listbox",   "menu",
      "menubar", "slider",    "spinbutton", "tree",    "treegrid",
      "grid",    "radiogroup", "tablist",  "scrollbar"};
  for (const char* r : kRoles) {
    if (EqualIgnoringAsciiCase(role, r)) {
      return true;
    }
  }
  return false;
}

bool BypassesAcceleration(const Node* node) {
  for (const Node* n = node; n; n = n->ParentOrShadowHostNode()) {
    if (IsEditable(*n)) {
      return true;
    }
    const auto* element = DynamicTo<Element>(n);
    if (!element) {
      continue;
    }
    if (IsA<HTMLInputElement>(*element) || IsA<HTMLTextAreaElement>(*element) ||
        IsA<HTMLSelectElement>(*element) || HasArrowOwningRole(*element)) {
      return true;
    }
  }
  return false;
}

}  // namespace

void SetArrowScrollSettings(bool acceleration_enabled,
                            double base_speed,
                            double max_speed) {
  Tracker().set_settings({.acceleration_enabled = acceleration_enabled,
                          .base_speed = base_speed,
                          .max_speed = max_speed});
}

ScopedArrowScroll::ScopedArrowScroll(const KeyboardEvent& event,
                                     const Node* focused_node,
                                     ui::ScrollGranularity granularity) {
  ++g_scope_depth;
  g_multiplier = 1.f;
  const int key_code = event.keyCode();
  const bool up_down = key_code == VKEY_UP || key_code == VKEY_DOWN;
  const bool plain =
      (event.GetModifiers() & WebInputEvent::kKeyModifiers) == 0;
  if (!up_down || !plain ||
      granularity != ui::ScrollGranularity::kScrollByLine) {
    return;
  }
  if (BypassesAcceleration(focused_node)) {
    Tracker().Reset();
    return;
  }
  g_multiplier = static_cast<float>(Tracker().OnArrowKeyDown(
      key_code == VKEY_UP ? -1 : 1, event.repeat(), base::TimeTicks::Now()));
}

ScopedArrowScroll::~ScopedArrowScroll() {
  if (--g_scope_depth == 0) {
    g_multiplier = 1.f;
  }
}

void OnArrowKeyUp(int key_code) {
  if (key_code == VKEY_UP) {
    Tracker().OnArrowKeyUp(-1);
  } else if (key_code == VKEY_DOWN) {
    Tracker().OnArrowKeyUp(1);
  }
}

float CurrentArrowScrollMultiplier() {
  return g_scope_depth > 0 ? g_multiplier : 1.f;
}

}  // namespace blink::arrow_scroll
