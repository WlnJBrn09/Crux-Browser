/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/content_settings/content_settings_util.h"

#include "crux/components/crux_ads/core/internal/global_state/global_state.h"

namespace crux_ads {

bool IsJavaScriptAllowed() {
  return GlobalState::GetInstance()->ContentSettings().allow_javascript;
}

}  // namespace crux_ads
