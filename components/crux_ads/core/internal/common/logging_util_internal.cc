/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/logging_util_internal.h"

#include "crux/components/crux_ads/core/internal/ads_client/ads_client_util.h"
#include "crux/components/crux_ads/core/internal/global_state/global_state.h"
#include "crux/components/crux_ads/core/public/ads_client/ads_client.h"

namespace crux_ads {

void Log(const char* const file,
         int line,
         int verbose_level,
         const std::string& message) {
  if (GlobalState::HasInstance()) {
    GetAdsClient().Log(file, line, verbose_level, message);
  }
}

}  // namespace crux_ads
