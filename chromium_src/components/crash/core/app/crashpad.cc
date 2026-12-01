/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "components/crash/core/app/crashpad.h"

#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_APPLE) || BUILDFLAG(IS_LINUX)
namespace {
// Split into two places to avoid patching:
// components/crux_vpn/app/v2/agent/main.cc
// Need keep it in sync
constexpr char kCruxVpnAgentAppProcessType[] = "crux-vpn-agent-app";

// Split into two places to avoid patching:
// components/crux_vpn/app/v2/helper/main.cc
// Need keep it in sync
constexpr char kCruxVpnHelperAppProcessType[] = "crux-vpn-helper-app";

#if BUILDFLAG(IS_WIN)
// Split into two places to avoid patching:
// NOLINTNEXTLINE
// components\crux_vpn\browser\connection\win\crux_vpn_helper\crux_vpn_helper_crash_reporter_client.cc
// Need keep it in sync
constexpr char kCruxVPNHelperProcessType[] = "crux-vpn-helper";

// Split into two places to avoid patching:
// NOLINTNEXTLINE
// components\crux_vpn\browser\connection\wireguard\win\crux_vpn_wireguard_service\crux_wireguard_service_crash_reporter_client.cc
// Need keep it in sync
constexpr char kCruxWireguardProcessType[] = "crux-vpn-wireguard-service";
#endif  // BUILDFLAG(IS_WIN)
}  // namespace

#if BUILDFLAG(IS_WIN)
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_CRASHPAD_VPN_V1_PROCESS_TYPES     \
  process_type == kCruxVPNHelperProcessType || \
      process_type == kCruxWireguardProcessType ||
#else
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_CRASHPAD_VPN_V1_PROCESS_TYPES
#endif  // BUILDFLAG(IS_WIN)

#define CRUX_INITIALIZE_CRASHPAD_IMPL_PROCESS_TYPE    \
  process_type == kCruxVpnAgentAppProcessType ||      \
      process_type == kCruxVpnHelperAppProcessType || \
      CRUX_CRASHPAD_VPN_V1_PROCESS_TYPES

#endif  // BUILDFLAG(IS_WIN) || BUILDFLAG(IS_APPLE) || BUILDFLAG(IS_LINUX)

#include <components/crash/core/app/crashpad.cc>
#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_APPLE) || BUILDFLAG(IS_LINUX)
#undef CRUX_CRASHPAD_VPN_V1_PROCESS_TYPES
#undef CRUX_INITIALIZE_CRASHPAD_IMPL_PROCESS_TYPE
#endif
