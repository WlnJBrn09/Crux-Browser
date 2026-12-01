/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_origin/crux_origin_utils.h"

#include "base/feature_list.h"
#include "base/strings/strcat.h"
#include "crux/components/crux_origin/crux_origin_policy_manager.h"
#include "crux/components/crux_origin/features.h"

namespace crux_origin {

bool IsCruxOriginFeatureEnabled() {
  return base::FeatureList::IsEnabled(features::kCruxOrigin);
}

bool IsCruxOriginPurchased() {
  if (!IsCruxOriginFeatureEnabled()) {
    return false;
  }
  auto* manager = CruxOriginPolicyManager::GetInstance();
  return manager->IsInitialized() && manager->IsPurchased();
}

std::string GetCruxOriginPrefKey(std::string_view policy_key,
                                  std::optional<std::string_view> profile_id) {
  if (!profile_id.has_value()) {
    return std::string(policy_key);
  }

  // For profile prefs, use profile_id.policy_key format
  CHECK(!profile_id.value().empty());
  return base::StrCat({profile_id.value(), ".", policy_key});
}

}  // namespace crux_origin
