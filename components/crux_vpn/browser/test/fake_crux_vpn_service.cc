/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_vpn/browser/test/fake_crux_vpn_service.h"

#include "crux/components/skus/browser/skus_utils.h"

namespace crux_vpn {

bool FakeCruxVpnService::IsCruxVPNEnabled() const {
  return true;
}

bool FakeCruxVpnService::IsPurchased() const {
  return true;
}

std::string FakeCruxVpnService::GetCurrentEnvironment() const {
  return skus::kEnvProduction;
}

#if !BUILDFLAG(IS_ANDROID)

bool FakeCruxVpnService::IsConnected() const {
  return false;
}

mojom::ConnectionState FakeCruxVpnService::GetConnectionState() const {
  return mojom::ConnectionState::DISCONNECTED;
}

std::string FakeCruxVpnService::GetLastConnectionError() const {
  return {};
}

#endif  // !BUILDFLAG(IS_ANDROID)

}  // namespace crux_vpn
