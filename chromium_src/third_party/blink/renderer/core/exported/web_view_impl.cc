/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "third_party/blink/renderer/core/exported/web_view_impl.h"

#include "crux/third_party/blink/renderer/core/crux/crux_arrow_scroll.h"
#include "third_party/blink/public/common/web_preferences/web_preferences.h"
#include "third_party/blink/public/platform/web_runtime_features.h"
#include "third_party/blink/renderer/platform/runtime_enabled_features.h"

// not a funtions because Set* methods are protected and WebView is a friend of
// RuntimeEnabledFeatures.
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_APPLY_WEB_PREFERENCES(prefs)                       \
  {                                                              \
    RuntimeEnabledFeatures::SetCruxIsInTorContextEnabled(       \
        prefs.is_tor_window);                                    \
    if (prefs.is_tor_window) {                                   \
      RuntimeEnabledFeatures::SetWebShareEnabled(false);         \
    }                                                            \
    RuntimeEnabledFeatures::SetCruxGlobalPrivacyControlEnabled( \
        prefs.global_privacy_control_enabled);                   \
    arrow_scroll::SetArrowScrollSettings(                                \
        prefs.crux_arrow_scroll_acceleration_enabled,            \
        prefs.crux_arrow_scroll_base_speed,                      \
        prefs.crux_arrow_scroll_max_speed);                      \
  }

#define SetAccelerated2dCanvasEnabled(...)    \
  SetAccelerated2dCanvasEnabled(__VA_ARGS__); \
  CRUX_APPLY_WEB_PREFERENCES(prefs)

#include <third_party/blink/renderer/core/exported/web_view_impl.cc>

#undef SetAccelerated2dCanvasEnabled
#undef CRUX_APPLY_WEB_PREFERENCES
