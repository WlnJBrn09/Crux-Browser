/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_COMPONENTS_POLICY_CORE_BROWSER_POLICY_CONVERSIONS_H_
#define CRUX_CHROMIUM_SRC_COMPONENTS_POLICY_CORE_BROWSER_POLICY_CONVERSIONS_H_

#include "components/grit/crux_components_strings.h"
#include "components/policy/core/common/policy_types.h"
#include "components/strings/grit/components_strings.h"

// Capture the original number
constexpr int kCruxPolicySourceRestrictedManagedGuest =
    IDS_POLICY_SOURCE_RESTRICTED_MANAGED_GUEST_SESSION_OVERRIDE;

// Override macro: inject your Crux entry right after EnterpriseDefault
#undef IDS_POLICY_SOURCE_RESTRICTED_MANAGED_GUEST_SESSION_OVERRIDE
#define IDS_POLICY_SOURCE_RESTRICTED_MANAGED_GUEST_SESSION_OVERRIDE \
  kCruxPolicySourceRestrictedManagedGuest                          \
  }                                                                 \
  , {                                                               \
    "policySourceCrux", IDS_POLICY_SOURCE_CRUX

#include <components/policy/core/browser/policy_conversions.h>  // IWYU pragma: export

#undef IDS_POLICY_SOURCE_RESTRICTED_MANAGED_GUEST_SESSION_OVERRIDE

#define IDS_POLICY_SOURCE_RESTRICTED_MANAGED_GUEST_SESSION_OVERRIDE \
  kCruxPolicySourceRestrictedManagedGuest

#endif  // CRUX_CHROMIUM_SRC_COMPONENTS_POLICY_CORE_BROWSER_POLICY_CONVERSIONS_H_
