/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_APP_V2_SHARED_SWITCHES_H_
#define CRUX_COMPONENTS_CRUX_VPN_APP_V2_SHARED_SWITCHES_H_

namespace crux_vpn::v2::switches {

inline constexpr char kVpnAppLogFile[] = "log-file";
inline constexpr char kVpnAppConsole[] = "console";
inline constexpr char kVpnAppProcessType[] = "type";
inline constexpr char kVpnAppUserDataDir[] = "user-data-dir";
inline constexpr char kVpnAppChannelName[] = "channel-name";

}  // namespace crux_vpn::v2::switches

#endif  // CRUX_COMPONENTS_CRUX_VPN_APP_V2_SHARED_SWITCHES_H_
