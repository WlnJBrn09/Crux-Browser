/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_UI_LINUX_LINUX_UI_H_
#define CRUX_CHROMIUM_SRC_UI_LINUX_LINUX_UI_H_

// The UI font is Crux's own (OpenMono Kinky); the size, weight and rendering
// still come from the desktop.
#define GetDefaultFontDescription                 \
  GetDefaultFontDescription_ChromiumImpl();       \
  FontSettings GetDefaultFontDescription

#include <ui/linux/linux_ui.h>  // IWYU pragma: export

#undef GetDefaultFontDescription

#endif  // CRUX_CHROMIUM_SRC_UI_LINUX_LINUX_UI_H_
