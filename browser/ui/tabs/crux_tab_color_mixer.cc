/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/tabs/crux_tab_color_mixer.h"

#include <utility>

#include "base/containers/fixed_flat_map.h"
#include "base/feature_list.h"
#include "base/functional/bind.h"
#include "base/functional/callback_forward.h"
#include "base/logging.h"
#include "crux/browser/ui/color/crux_color_id.h"
#include "crux/ui/color/crux_ref_color_mixer.h"
#include "crux/ui/color/nala/nala_color_id.h"
#include "chrome/browser/themes/theme_properties.h"
#include "chrome/browser/ui/color/chrome_color_id.h"
#include "ui/color/color_id.h"
#include "ui/color/color_mixer.h"
#include "ui/color/color_provider.h"
#include "ui/color/color_provider_key.h"
#include "ui/color/color_recipe.h"
#include "ui/color/color_transform.h"
#include "ui/gfx/color_utils.h"


namespace tabs {

namespace {

// An achromatic user color carries no hue - SkColorToHSL() reports 0 for it,
// which HSLShift() would then apply as red. Its generated palette is already
// neutral, so use the palette colors without any tinting.
bool ShouldTintWithUserColor(const ui::ColorProviderKey& key) {
  if (!ShouldUseAccentTintedPalette(key)) {
    return false;
  }

  if (!key.user_color.has_value()) {
    return false;
  }

  const SkColor user_color = *key.user_color;
  return SkColorGetR(user_color) != SkColorGetG(user_color) ||
         SkColorGetG(user_color) != SkColorGetB(user_color);
}

SkColor GetActiveVerticalTabBackgroundColor(const ui::ColorProviderKey& key,
                                            SkColor input,
                                            const ui::ColorMixer& mixer) {
  const auto default_color =
      mixer.GetResultColor(nala::kColorDesktopbrowserTabbarActiveTabVertical);
  if (!ShouldTintWithUserColor(key)) {
    return default_color;
  }

  // Extract Hue of tab foreground color and apply Saturation and Lightness for
  // vertical tabs.
  color_utils::HSL hsl;
  color_utils::SkColorToHSL(*key.user_color, &hsl);

  hsl.s = 0.6;    // A little more saturation as default color is grayish.
  hsl.l = 0.485;  // A little bit darker

  return color_utils::HSLShift(default_color, hsl);
}

SkColor GetHoveredTabBackgroundColor(const ui::ColorProviderKey& key,
                                     nala::Color default_color_id,
                                     SkColor input,
                                     const ui::ColorMixer& mixer) {
  CHECK(default_color_id == nala::kColorDesktopbrowserTabbarHoverTabVertical ||
        default_color_id == nala::kColorDesktopbrowserTabbarHoverTabHorizontal);

  const auto default_color = mixer.GetResultColor(default_color_id);
  if (!ShouldTintWithUserColor(key)) {
    // Defaults to Nala if no user color.
    return default_color;
  }

  CHECK_EQ(std::to_underlying(ui::ColorProviderKey::ColorMode::kLight), 0);
  CHECK_EQ(std::to_underlying(ui::ColorProviderKey::ColorMode::kDark), 1);

  constexpr auto kHSLShiftMap =
      base::MakeFixedFlatMap<nala::Color, std::array<color_utils::HSL, 2>>({
          {nala::kColorDesktopbrowserTabbarHoverTabVertical,
           {color_utils::HSL{
                .h = -1, .s = 0.5, .l = 0.8},  // Light mode : lighter
            color_utils::HSL{
                .h = -1, .s = 0.6, .l = 0.5}}},  // Dark mode : More saturation
          {nala::kColorDesktopbrowserTabbarHoverTabHorizontal,
           {color_utils::HSL{
                .h = -1,
                .s = 0.9,
                .l = 0.8},  // Light-mode: More saturation and lighter
            color_utils::HSL{
                .h = -1,
                .s = 0.55,
                .l = 0.52}}},  // Dark-mode: A little more saturation
                               // and a little bit darker
      });

  const color_utils::HSL& shift =
      kHSLShiftMap.at(default_color_id).at(std::to_underlying(key.color_mode));
  return color_utils::HSLShift(default_color, shift);
}

SkColor GetSplitViewTileBackgroundColor(const ui::ColorProviderKey& key,
                                        nala::Color default_color_id,
                                        SkColor input,
                                        const ui::ColorMixer& mixer) {
  const auto default_color = mixer.GetResultColor(default_color_id);
  if (!ShouldTintWithUserColor(key)) {
    return default_color;
  }

  CHECK_EQ(std::to_underlying(ui::ColorProviderKey::ColorMode::kLight), 0);
  CHECK_EQ(std::to_underlying(ui::ColorProviderKey::ColorMode::kDark), 1);

  // Derive split view tile backgrounds similarly to hovered tab backgrounds,
  // keeping the original hue while adjusting saturation and lightness
  // depending on the color mode and orientation.
  constexpr auto kHSLShiftMap =
      base::MakeFixedFlatMap<nala::Color, std::array<color_utils::HSL, 2>>({
          {nala::kColorDesktopbrowserTabbarSplitViewBackgroundHorizontal,
           {color_utils::HSL{.h = -1, .s = 0.65, .l = 0.59},   // Light mode
            color_utils::HSL{.h = -1, .s = 0.55, .l = 0.4}}},  // Dark mode
          {nala::kColorDesktopbrowserTabbarSplitViewBackgroundVertical,
           {color_utils::HSL{.h = -1, .s = 0.5, .l = 0.52},    // Light mode
            color_utils::HSL{.h = -1, .s = 0.6, .l = 0.52}}},  // Dark mode
      });

  const color_utils::HSL& shift =
      kHSLShiftMap.at(default_color_id).at(std::to_underlying(key.color_mode));
  return color_utils::HSLShift(default_color, shift);
}

}  // namespace

void AddCruxTabThemeColorMixer(ui::ColorProvider* provider,
                                const ui::ColorProviderKey& key) {
  auto& mixer = provider->AddMixer();

  if (key.custom_theme) {
    mixer[kColorCruxSplitViewTileBackgroundHorizontal] = {
        SkColorSetARGB(0x1A, 0x00, 0x00, 0x00)};
    mixer[kColorCruxSplitViewTileBackgroundVertical] = {
        kColorCruxSplitViewTileBackgroundHorizontal};
    mixer[kColorCruxSplitViewTileBackgroundBorder] = {
        SkColorSetARGB(0x34, 0xFF, 0xFF, 0xFF)};
    mixer[kColorCruxSplitViewTileDivider] = {kColorTabDividerFrameActive};
    mixer[kColorCruxVerticalTabActiveBackground] = {
        kColorTabBackgroundInactiveFrameActive};
    mixer[kColorCruxVerticalTabHoveredBackground] = {
        ui::AlphaBlend(kColorCruxVerticalTabActiveBackground,
                       kColorCruxVerticalTabInactiveBackground,
                       /* 40% opacity */ 0.4 * SK_AlphaOPAQUE)};
  } else {
    mixer[kColorCruxSplitViewTileBackgroundHorizontal] = {base::BindRepeating(
        &GetSplitViewTileBackgroundColor, key,
        nala::kColorDesktopbrowserTabbarSplitViewBackgroundHorizontal)};
    mixer[kColorCruxSplitViewTileBackgroundVertical] = {base::BindRepeating(
        &GetSplitViewTileBackgroundColor, key,
        nala::kColorDesktopbrowserTabbarSplitViewBackgroundVertical)};
    mixer[kColorCruxSplitViewTileBackgroundBorder] = {SK_ColorTRANSPARENT};
    mixer[kColorCruxSplitViewTileDivider] = {
        nala::kColorDesktopbrowserTabbarSplitViewDivider};
    mixer[kColorCruxVerticalTabActiveBackground] = {
        base::BindRepeating(&GetActiveVerticalTabBackgroundColor, key)};
    mixer[kColorTabBackgroundInactiveHoverFrameActive] = {base::BindRepeating(
        &GetHoveredTabBackgroundColor, key,
        nala::kColorDesktopbrowserTabbarHoverTabHorizontal)};
    mixer[kColorCruxVerticalTabHoveredBackground] = {
        base::BindRepeating(&GetHoveredTabBackgroundColor, key,
                            nala::kColorDesktopbrowserTabbarHoverTabVertical)};
  }

  mixer[kColorCruxVerticalTabInactiveBackground] = {kColorToolbar};
  mixer[kColorCruxVerticalTabSeparator] = {
      nala::kColorDesktopbrowserToolbarButtonOutline};
  mixer[kColorCruxVerticalTabNTBIconColor] = {
      kColorTabForegroundInactiveFrameActive};
  mixer[kColorCruxVerticalTabNTBTextColor] = {
      kColorTabForegroundInactiveFrameActive};
  mixer[kColorCruxVerticalTabNTBShortcutTextColor] = {
      kColorTabForegroundActiveFrameActive};
  mixer[kColorCruxSplitViewMenuItemIcon] = {nala::kColorIconDefault};
  mixer[kColorCruxSplitViewUrl] = {nala::kColorTextTertiary};
  mixer[kColorCruxSplitViewMenuButtonBorder] = {nala::kColorDividerSubtle};
  mixer[kColorCruxSplitViewActiveWebViewBorder] = {nala::kColorPrimary50};
  mixer[kColorCruxSplitViewMenuButtonBackground] = {
      nala::kColorContainerBackground};
  mixer[kColorCruxSplitViewMenuButtonIcon] = {nala::kColorIconInteractive};

  mixer[kColorCruxSharedPinnedTabDummyViewThumbnailBorder] = {
      nala::kColorDividerSubtle};
  mixer[kColorCruxSharedPinnedTabDummyViewDescription] = {
      nala::kColorTextSecondary};
  mixer[kColorCruxSharedPinnedTabDummyViewTitle] = {nala::kColorTextPrimary};
  mixer[kColorCruxSharedPinnedTabDummyViewBackground] = {
      nala::kColorContainerBackground};
  mixer[kColorCruxSplitViewInactiveWebViewBorder] = {
      nala::kColorDesktopbrowserToolbarButtonOutline};

  auto& postprocessing_mixer = provider->AddPostprocessingMixer();
  auto apply_opacity_for_inactive_tab_foreground =
      base::BindRepeating([](SkColor input, const ui::ColorMixer& mixer) {
        return SkColorSetA(input,
                           0xFF * 0.7);  // 70% opacity of the input
      });

  postprocessing_mixer[kColorTabForegroundInactiveFrameActive] =
      ui::ColorTransform(apply_opacity_for_inactive_tab_foreground);
  postprocessing_mixer[kColorTabForegroundInactiveFrameInactive] =
      ui::ColorTransform(apply_opacity_for_inactive_tab_foreground);
  // Upstream's hover IDs reference the ones above, but references skip
  // postprocessing mixers, so repeat the adjustment.
  postprocessing_mixer[kColorTabForegroundInactiveHoverFrameActive] =
      ui::ColorTransform(apply_opacity_for_inactive_tab_foreground);
  postprocessing_mixer[kColorTabForegroundInactiveHoverFrameInactive] =
      ui::ColorTransform(apply_opacity_for_inactive_tab_foreground);
}

void AddCruxTabPrivateThemeColorMixer(ui::ColorProvider* provider,
                                       const ui::ColorProviderKey& key) {
  auto& mixer = provider->AddMixer();
  mixer[kColorCruxVerticalTabActiveBackground] = {
      nala::kColorPrimitivePrivateWindow30};
  mixer[kColorCruxVerticalTabInactiveBackground] = {
      mixer.GetResultColor(kColorToolbar)};
  mixer[kColorCruxVerticalTabHoveredBackground] = {
      nala::kColorPrimitivePrivateWindow15};
  mixer[kColorCruxSplitViewTileBackgroundHorizontal] = {
      nala::kColorPrimitivePrivateWindow10};
  mixer[kColorCruxSplitViewTileBackgroundVertical] = {
      nala::kColorPrimitivePrivateWindow5};
  mixer[kColorCruxSplitViewTileDivider] = {
      nala::kColorPrimitivePrivateWindow20};
  mixer[kColorCruxSplitViewTileBackgroundBorder] = {SK_ColorTRANSPARENT};
}

void AddCruxTabTorThemeColorMixer(ui::ColorProvider* provider,
                                   const ui::ColorProviderKey& key) {
  auto& mixer = provider->AddMixer();
  mixer[kColorCruxVerticalTabActiveBackground] = {
      nala::kColorPrimitiveTorWindow30};
  mixer[kColorCruxVerticalTabInactiveBackground] = {
      mixer.GetResultColor(kColorToolbar)};
  mixer[kColorCruxVerticalTabHoveredBackground] = {
      nala::kColorPrimitiveTorWindow15};
  mixer[kColorCruxSplitViewTileBackgroundHorizontal] = {
      nala::kColorPrimitiveTorWindow10};
  mixer[kColorCruxSplitViewTileBackgroundVertical] = {
      nala::kColorPrimitiveTorWindow5};
  mixer[kColorCruxSplitViewTileDivider] = {nala::kColorPrimitiveTorWindow20};
  mixer[kColorCruxSplitViewTileBackgroundBorder] = {SK_ColorTRANSPARENT};
}

}  // namespace tabs
