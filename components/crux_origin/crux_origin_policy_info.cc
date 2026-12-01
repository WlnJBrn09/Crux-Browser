/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_origin/crux_origin_policy_info.h"

namespace crux_origin {

CruxOriginPolicyInfo::CruxOriginPolicyInfo() = default;

CruxOriginPolicyInfo::CruxOriginPolicyInfo(
    const std::string& pref_name,
    bool default_value,
    bool user_settable,
    const std::string& crux_origin_pref_key)
    : pref_name(pref_name),
      default_value(default_value),
      user_settable(user_settable),
      crux_origin_pref_key(crux_origin_pref_key) {}

CruxOriginPolicyInfo::~CruxOriginPolicyInfo() = default;

CruxOriginPolicyInfo::CruxOriginPolicyInfo(CruxOriginPolicyInfo&&) = default;

CruxOriginPolicyInfo& CruxOriginPolicyInfo::operator=(
    CruxOriginPolicyInfo&&) = default;

}  // namespace crux_origin
