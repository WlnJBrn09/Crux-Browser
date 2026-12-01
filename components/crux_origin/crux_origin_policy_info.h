/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_POLICY_INFO_H_
#define CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_POLICY_INFO_H_

#include <string>

#include "base/containers/flat_map.h"
#include "base/values.h"

namespace crux_origin {

// Complete runtime information for a CruxOrigin-controlled preference.
// This combines data from kCruxSimplePolicyMap (pref_name, policy_key) with
// CruxOrigin-specific metadata (default_value, scope, user_settable) to create
// the final preference definition used throughout the system.
struct CruxOriginPolicyInfo {
  CruxOriginPolicyInfo();
  CruxOriginPolicyInfo(const std::string& pref_name,
                        bool default_value,
                        bool user_settable,
                        const std::string& crux_origin_pref_key);
  ~CruxOriginPolicyInfo();

  // Copy operations are deleted to enforce move semantics
  CruxOriginPolicyInfo(const CruxOriginPolicyInfo&) = delete;
  CruxOriginPolicyInfo& operator=(const CruxOriginPolicyInfo&) = delete;

  CruxOriginPolicyInfo(CruxOriginPolicyInfo&&);
  CruxOriginPolicyInfo& operator=(CruxOriginPolicyInfo&&);

  std::string pref_name;
  bool default_value;
  bool user_settable;  // Whether this pref has UI for user control
  std::string crux_origin_pref_key;  // Key used in crux_policies dictionary
};

using CruxOriginPolicyMap = base::flat_map<std::string, CruxOriginPolicyInfo>;

}  // namespace crux_origin

#endif  // CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_POLICY_INFO_H_
