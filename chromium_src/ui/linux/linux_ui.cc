/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "ui/linux/linux_ui.h"

#define GetDefaultFontDescription GetDefaultFontDescription_ChromiumImpl
#include <ui/linux/linux_ui.cc>
#undef GetDefaultFontDescription

namespace ui {

LinuxUi::FontSettings LinuxUi::GetDefaultFontDescription() {
  FontSettings settings = GetDefaultFontDescription_ChromiumImpl();
  // Shipped with the browser (crux/resources/fonts); fontconfig falls back
  // to the desktop font if it is missing.
  settings.family = "OpenMono Kinky";
  return settings;
}

}  // namespace ui
