/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_COMMAND_LINE_SWITCHES_COMMAND_LINE_SWITCHES_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_COMMAND_LINE_SWITCHES_COMMAND_LINE_SWITCHES_UTIL_H_

#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

static_assert(BUILDFLAG(ENABLE_CRUX_ADS));

namespace crux_ads {

// Builds CommandLineSwitches based on command line arguments and environment.
mojom::CommandLineSwitchesPtr BuildCommandLineSwitches();

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_COMMAND_LINE_SWITCHES_COMMAND_LINE_SWITCHES_UTIL_H_
