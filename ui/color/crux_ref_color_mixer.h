// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_UI_COLOR_CRUX_REF_COLOR_MIXER_H_
#define CRUX_UI_COLOR_CRUX_REF_COLOR_MIXER_H_

#include "ui/color/color_provider.h"
#include "ui/color/color_provider_key.h"

namespace ui {

// This adds colors which are part of the Material Design Palette that Chromium
// doesn't define (as it doesn't need them) and redefines the baseline color
// palette to be slightly cooler.
void AddCruxRefColorMixer(ColorProvider* provider,
                           const ColorProviderKey& key);

// Returns true if `key` carries a real user/accent color that should drive
// palette generation (i.e. not baseline and not grayscale).
bool ShouldUseAccentTintedPalette(const ColorProviderKey& key);

}  // namespace ui

#endif  // CRUX_UI_COLOR_CRUX_REF_COLOR_MIXER_H_
