/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_USER_AGENT_COMMON_BRAND_NAMES_H_
#define CRUX_COMPONENTS_CRUX_USER_AGENT_COMMON_BRAND_NAMES_H_

namespace crux_user_agent {

// Brand names as they appear in navigator.userAgentData brand lists. Sites on
// the crux-checks.txt list report kGoogleChromeBrand instead of kCruxBrand.
// Note the Sec-CH-UA header rewrite matches on quoted variants of these, see
// crux/browser/net/crux_user_agent_network_delegate_helper.cc.
inline constexpr char kCruxBrand[] = "Crux";
inline constexpr char kGoogleChromeBrand[] = "Google Chrome";

}  // namespace crux_user_agent

#endif  // CRUX_COMPONENTS_CRUX_USER_AGENT_COMMON_BRAND_NAMES_H_
