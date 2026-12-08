/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/ui/color/crux_system_palette.h"

#include "testing/gtest/include/gtest/gtest.h"

namespace crux {

TEST(CruxSystemPaletteTest, ParsesOmarchyColors) {
  const auto palette = ParseSystemPalette(R"(mode = "dark"

accent = "#7aa2f7"
selection = "#292e42"
background = "#1a1b26"
dark_background = "#13141c"
lighter_background = "#24283b"
foreground = "#a9b1d6"
red = "#f7768e"
)");
  ASSERT_TRUE(palette);
  EXPECT_TRUE(palette->dark);
  EXPECT_EQ(palette->background, SkColorSetRGB(0x1a, 0x1b, 0x26));
  EXPECT_EQ(palette->foreground, SkColorSetRGB(0xa9, 0xb1, 0xd6));
  EXPECT_EQ(palette->accent, SkColorSetRGB(0x7a, 0xa2, 0xf7));
  EXPECT_EQ(palette->dark_background, SkColorSetRGB(0x13, 0x14, 0x1c));
  EXPECT_EQ(palette->lighter_background, SkColorSetRGB(0x24, 0x28, 0x3b));
  EXPECT_EQ(palette->selection, SkColorSetRGB(0x29, 0x2e, 0x42));
  EXPECT_EQ(palette->red, SkColorSetRGB(0xf7, 0x76, 0x8e));
}

TEST(CruxSystemPaletteTest, FallsBackToBlueAndGuessesMode) {
  const auto palette = ParseSystemPalette(
      "background = \"#fafafa\"\nforeground = \"#202020\"\n"
      "blue = \"#1060c0\"  # comment after the value\n");
  ASSERT_TRUE(palette);
  EXPECT_FALSE(palette->dark);
  EXPECT_EQ(palette->accent, SkColorSetRGB(0x10, 0x60, 0xc0));
}

TEST(CruxSystemPaletteTest, RejectsIncompleteOrMalformedFiles) {
  EXPECT_FALSE(ParseSystemPalette(""));
  EXPECT_FALSE(ParseSystemPalette("background = \"#000000\"\n"));
  EXPECT_FALSE(ParseSystemPalette(
      "background = \"#00000\"\nforeground = \"#ffffff\"\n"
      "accent = \"#ff0000\"\n"));
  EXPECT_FALSE(ParseSystemPalette(
      "background = #000000\nforeground = \"#ffffff\"\naccent = \"#f00\"\n"));
}

}  // namespace crux
