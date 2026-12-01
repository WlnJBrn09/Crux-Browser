/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_data/dynamic/diagnostic_id_user_data.h"

#include <string>
#include <string_view>

#include "base/uuid.h"
#include "crux/components/crux_ads/core/internal/prefs/pref_util.h"
#include "crux/components/crux_ads/core/internal/settings/settings.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"

namespace crux_ads {

namespace {
constexpr std::string_view kDiagnosticIdKey = "diagnosticId";
}  // namespace

base::DictValue BuildDiagnosticIdUserData() {
  if (!UserHasJoinedCruxRewards()) {
    return {};
  }

  const std::string diagnostic_id = GetProfileStringPref(prefs::kDiagnosticId);

  const base::Uuid uuid = base::Uuid::ParseCaseInsensitive(diagnostic_id);
  if (!uuid.is_valid()) {
    // Invalid diagnotic id.
    return {};
  }

  return base::DictValue().Set(kDiagnosticIdKey, diagnostic_id);
}

}  // namespace crux_ads
