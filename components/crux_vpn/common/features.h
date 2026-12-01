/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_COMMON_FEATURES_H_
#define CRUX_COMPONENTS_CRUX_VPN_COMMON_FEATURES_H_

#include "base/feature_list.h"
#include "build/build_config.h"

namespace crux_vpn {
namespace features {

BASE_DECLARE_FEATURE(kCruxVPN);
BASE_DECLARE_FEATURE(kCruxVPNExperimentalV2);
BASE_DECLARE_FEATURE(kCruxVPNLinkSubscriptionAndroidUI);
#if BUILDFLAG(IS_WIN)
BASE_DECLARE_FEATURE(kCruxVPNDnsProtection);
BASE_DECLARE_FEATURE(kCruxVPNUseWireguardService);
#endif
#if BUILDFLAG(IS_MAC)
BASE_DECLARE_FEATURE(kCruxVPNEnableWireguardForOSX);
#endif
}  // namespace features
}  // namespace crux_vpn

#endif  // CRUX_COMPONENTS_CRUX_VPN_COMMON_FEATURES_H_
