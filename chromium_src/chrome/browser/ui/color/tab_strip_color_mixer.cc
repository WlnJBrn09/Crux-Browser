/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/browser/ui/color/tab_strip_color_mixer.h"

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/color/crux_color_mixer.h"
#include "crux/browser/ui/tabs/crux_tab_color_mixer.h"
#endif  // !BUILDFLAG(IS_ANDROID)

namespace {

void AddCruxTabStripColorMixer(ui::ColorProvider* provider,
                                const ui::ColorProviderKey& key) {
#if !BUILDFLAG(IS_ANDROID)
  AddBravifiedTabStripColorMixer(provider, key);
#endif  // !BUILDFLAG(IS_ANDROID)
}

}  // namespace

#include <chrome/browser/ui/color/tab_strip_color_mixer.cc>
