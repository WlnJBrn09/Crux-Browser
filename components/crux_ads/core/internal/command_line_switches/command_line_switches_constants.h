/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMAND_LINE_SWITCHES_COMMAND_LINE_SWITCHES_CONSTANTS_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMAND_LINE_SWITCHES_COMMAND_LINE_SWITCHES_CONSTANTS_H_

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-shared.h"
#include "build/build_config.h"

namespace crux_ads {

#if defined(OFFICIAL_BUILD)
inline constexpr mojom::EnvironmentType kDefaultEnvironmentType =
    mojom::EnvironmentType::kProduction;
#else   // OFFICIAL_BUILD
inline constexpr mojom::EnvironmentType kDefaultEnvironmentType =
    mojom::EnvironmentType::kStaging;
#endif  // !OFFICIAL_BUILD

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMAND_LINE_SWITCHES_COMMAND_LINE_SWITCHES_CONSTANTS_H_
