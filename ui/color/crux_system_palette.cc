/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/ui/color/crux_system_palette.h"

#include <cstdint>
#include <map>
#include <string>
#include <utility>

#include "base/environment.h"
#include "base/files/file_util.h"
#include "base/strings/cstring_view.h"
#include "base/nix/xdg_util.h"
#include "base/strings/string_number_conversions.h"
#include "base/strings/string_split.h"
#include "base/strings/string_util.h"
#include "ui/gfx/color_utils.h"

namespace crux {

namespace {

// A theme file is a few hundred bytes; anything far larger is not one.
constexpr size_t kMaxFileSize = 64 * 1024;

std::optional<SkColor> ParseHex(std::string_view value) {
  if (value.size() != 7 || value[0] != '#') {
    return std::nullopt;
  }
  uint32_t rgb = 0;
  if (!base::HexStringToUInt(value.substr(1), &rgb)) {
    return std::nullopt;
  }
  return SkColorSetRGB((rgb >> 16) & 0xff, (rgb >> 8) & 0xff, rgb & 0xff);
}

std::optional<SystemPalette>& Current() {
  static std::optional<SystemPalette> palette;
  return palette;
}

base::FilePath HomeRelative(base::cstring_view xdg_var, const char* fallback) {
  auto env = base::Environment::Create();
  return base::nix::GetXDGDirectory(env.get(), xdg_var, fallback);
}

}  // namespace

std::optional<SystemPalette> ParseSystemPalette(std::string_view toml) {
  std::map<std::string, SkColor, std::less<>> colors;
  std::optional<bool> dark;
  for (std::string_view line : base::SplitStringPiece(
           toml, "\n", base::TRIM_WHITESPACE, base::SPLIT_WANT_NONEMPTY)) {
    if (line.starts_with('#')) {
      continue;  // A comment.
    }
    const size_t eq = line.find('=');
    if (eq == std::string_view::npos) {
      continue;
    }
    std::string_view key =
        base::TrimWhitespaceASCII(line.substr(0, eq), base::TRIM_ALL);
    std::string_view value =
        base::TrimWhitespaceASCII(line.substr(eq + 1), base::TRIM_ALL);
    if (value.size() < 2 || value.front() != '"') {
      continue;
    }
    const size_t close = value.find('"', 1);
    if (close == std::string_view::npos) {
      continue;
    }
    value = value.substr(1, close - 1);
    if (key == "mode") {
      if (value == "dark" || value == "light") {
        dark = value == "dark";
      }
      continue;
    }
    if (auto color = ParseHex(value)) {
      colors.emplace(std::string(key), *color);
    }
  }

  auto get = [&](std::string_view key) -> std::optional<SkColor> {
    auto it = colors.find(key);
    return it == colors.end() ? std::nullopt : std::make_optional(it->second);
  };
  const auto background = get("background");
  const auto foreground = get("foreground");
  auto accent = get("accent");
  if (!accent) {
    accent = get("blue");
  }
  if (!background || !foreground || !accent) {
    return std::nullopt;
  }

  SystemPalette p;
  p.dark = dark.value_or(color_utils::IsDark(*background));
  p.background = *background;
  p.foreground = *foreground;
  p.accent = *accent;
  // Shades a theme may leave out: nudge the background away from (dark) or
  // toward (lighter) the foreground.
  p.dark_background = get("dark_background")
                          .value_or(color_utils::AlphaBlend(
                              p.dark ? SK_ColorBLACK : SK_ColorWHITE,
                              p.background, 0.25f));
  p.lighter_background = get("lighter_background")
                             .value_or(color_utils::AlphaBlend(
                                 p.foreground, p.background, 0.08f));
  p.dark_foreground = get("dark_foreground")
                          .value_or(color_utils::AlphaBlend(
                              p.foreground, p.background, 0.55f));
  p.selection = get("selection").value_or(
      color_utils::AlphaBlend(p.accent, p.background, 0.3f));
  p.muted = get("muted").value_or(
      color_utils::AlphaBlend(p.foreground, p.background, 0.3f));
  p.red = get("red").value_or(SkColorSetRGB(0xe0, 0x5a, 0x5a));
  p.green = get("green").value_or(SkColorSetRGB(0x5a, 0xb4, 0x6e));
  p.yellow = get("yellow").value_or(SkColorSetRGB(0xd8, 0xb0, 0x4a));
  return p;
}

std::vector<base::FilePath> GetSystemPaletteFiles() {
  return {
      HomeRelative(base::nix::kXdgConfigHomeEnvVar, ".config")
          .Append("crux-browser/colors.toml"),
      HomeRelative("XDG_STATE_HOME", ".local/state")
          .Append("omarchy/current/theme/colors.toml"),
  };
}

std::vector<base::FilePath> GetSystemPaletteWatchDirs() {
  return {
      HomeRelative(base::nix::kXdgConfigHomeEnvVar, ".config")
          .Append("crux-browser"),
      // Omarchy swaps current/theme when the theme changes.
      HomeRelative("XDG_STATE_HOME", ".local/state")
          .Append("omarchy/current"),
  };
}

std::optional<SystemPalette> LoadSystemPalette() {
  for (const base::FilePath& file : GetSystemPaletteFiles()) {
    std::string contents;
    if (!base::ReadFileToStringWithMaxSize(file, &contents, kMaxFileSize)) {
      continue;
    }
    if (auto palette = ParseSystemPalette(contents)) {
      return palette;
    }
  }
  return std::nullopt;
}

const std::optional<SystemPalette>& GetSystemPalette() {
  return Current();
}

bool SetSystemPalette(std::optional<SystemPalette> palette) {
  if (Current() == palette) {
    return false;
  }
  Current() = std::move(palette);
  return true;
}

}  // namespace crux
