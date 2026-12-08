/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_UI_COLOR_CRUX_SYSTEM_PALETTE_H_
#define CRUX_UI_COLOR_CRUX_SYSTEM_PALETTE_H_

#include <optional>
#include <string_view>
#include <vector>

#include "base/component_export.h"
#include "base/files/file_path.h"
#include "third_party/skia/include/core/SkColor.h"

namespace crux {

// The desktop's color theme, which Crux paints its UI with. Read from a
// colors.toml file: the user's ~/.config/crux-browser/colors.toml if there
// is one, otherwise Omarchy's current theme. Without either, Crux follows the
// desktop's light/dark setting and accent color (xdg-desktop-portal) instead.
struct SystemPalette {
  bool dark = true;
  SkColor background = SK_ColorBLACK;
  SkColor foreground = SK_ColorWHITE;
  SkColor accent = SK_ColorWHITE;
  // Optional shades; derived from the ones above when a theme omits them.
  SkColor dark_background = SK_ColorBLACK;
  SkColor lighter_background = SK_ColorBLACK;
  SkColor dark_foreground = SK_ColorWHITE;
  SkColor selection = SK_ColorBLACK;
  SkColor muted = SK_ColorBLACK;
  SkColor red = SK_ColorRED;
  SkColor green = SK_ColorGREEN;
  SkColor yellow = SK_ColorYELLOW;

  friend bool operator==(const SystemPalette&, const SystemPalette&) = default;
};

// Parses a colors.toml (`key = "#rrggbb"` lines, plus `mode = "dark"` or
// `"light"`). Needs at least background, foreground and an accent (`accent`
// or `blue`).
COMPONENT_EXPORT(CRUX_SYSTEM_PALETTE)
std::optional<SystemPalette> ParseSystemPalette(std::string_view toml);

// The files a palette is read from, most preferred first.
COMPONENT_EXPORT(CRUX_SYSTEM_PALETTE)
std::vector<base::FilePath> GetSystemPaletteFiles();

// Directories whose changes mean the palette may have changed.
COMPONENT_EXPORT(CRUX_SYSTEM_PALETTE)
std::vector<base::FilePath> GetSystemPaletteWatchDirs();

// Reads the first palette file that parses. Blocking.
COMPONENT_EXPORT(CRUX_SYSTEM_PALETTE)
std::optional<SystemPalette> LoadSystemPalette();

// The palette the UI is painted with. UI thread only.
COMPONENT_EXPORT(CRUX_SYSTEM_PALETTE)
const std::optional<SystemPalette>& GetSystemPalette();

// Returns true if the palette changed.
COMPONENT_EXPORT(CRUX_SYSTEM_PALETTE)
bool SetSystemPalette(std::optional<SystemPalette> palette);

}  // namespace crux

#endif  // CRUX_UI_COLOR_CRUX_SYSTEM_PALETTE_H_
