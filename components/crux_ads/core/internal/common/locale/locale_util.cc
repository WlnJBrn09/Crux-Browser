/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/public/common/locale/locale_util.h"

#include "crux/components/crux_ads/core/internal/common/locale/locale.h"

namespace crux_ads {

std::string CurrentLanguageCode() {
  return Locale::GetInstance().GetLanguageCode();
}

std::string CurrentCountryCode() {
  return Locale::GetInstance().GetCountryCode();
}

}  // namespace crux_ads
