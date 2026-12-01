/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/command_line_switches/environment/environment_flag_util.h"

#include "crux/components/crux_ads/core/internal/global_state/global_state.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

namespace crux_ads {

bool IsProductionEnvironment() {
  return GlobalState::GetInstance()->CommandLineSwitches().environment_type ==
         mojom::EnvironmentType::kProduction;
}

}  // namespace crux_ads
