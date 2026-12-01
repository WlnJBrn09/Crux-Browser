/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_POLICY_CRUX_POLICY_OBSERVER_H_
#define CRUX_COMPONENTS_CRUX_POLICY_CRUX_POLICY_OBSERVER_H_

#include <string_view>

#include "base/observer_list_types.h"

namespace crux_policy {

// Observer interface for objects that need to be notified when
// Crux policies are loaded/changed.
class CruxPolicyObserver : public base::CheckedObserver {
 public:
  // Called when Crux policies become available or are updated.
  virtual void OnCruxPoliciesReady() = 0;

  // Called when a browser-level policy preference is changed.
  virtual void OnBrowserPolicyChanged(std::string_view policy_key) {}

  // Called when a profile-level policy preference is changed.
  virtual void OnProfilePolicyChanged(std::string_view policy_key,
                                      std::string_view profile_id) {}
};

}  // namespace crux_policy

#endif  // CRUX_COMPONENTS_CRUX_POLICY_CRUX_POLICY_OBSERVER_H_
