/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_BROWSER_CRUX_VPN_SERVICE_DELEGATE_H_
#define CRUX_COMPONENTS_CRUX_VPN_BROWSER_CRUX_VPN_SERVICE_DELEGATE_H_

#include "crux/components/crux_vpn/common/mojom/crux_vpn.mojom.h"

namespace crux_vpn {

class CruxVPNServiceDelegate {
 public:
  CruxVPNServiceDelegate() = default;
  virtual ~CruxVPNServiceDelegate() = default;

  CruxVPNServiceDelegate(const CruxVPNServiceDelegate&) = delete;
  CruxVPNServiceDelegate& operator=(const CruxVPNServiceDelegate&) = delete;

  virtual void WriteConnectionState(mojom::ConnectionState state) = 0;
  virtual void ShowCruxVpnStatusTrayIcon() = 0;
  virtual void SetAllowLanTraffic(bool allow) = 0;
};

}  // namespace crux_vpn

#endif  // CRUX_COMPONENTS_CRUX_VPN_BROWSER_CRUX_VPN_SERVICE_DELEGATE_H_
