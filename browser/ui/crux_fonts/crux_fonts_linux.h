/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_FONTS_CRUX_FONTS_LINUX_H_
#define CRUX_BROWSER_UI_CRUX_FONTS_CRUX_FONTS_LINUX_H_

namespace crux_fonts {

// Adds the fonts shipped in <browser dir>/fonts (OpenMono Kinky, the UI font)
// to the process's fontconfig, which the UI and the renderers' font service
// both use. Call before any UI text is laid out.
void RegisterBundledFonts();

}  // namespace crux_fonts

#endif  // CRUX_BROWSER_UI_CRUX_FONTS_CRUX_FONTS_LINUX_H_
