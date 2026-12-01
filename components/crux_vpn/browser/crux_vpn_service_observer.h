/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_BROWSER_CRUX_VPN_SERVICE_OBSERVER_H_
#define CRUX_COMPONENTS_CRUX_VPN_BROWSER_CRUX_VPN_SERVICE_OBSERVER_H_

#include <optional>
#include <string>

#include "crux/components/crux_vpn/common/mojom/crux_vpn.mojom.h"
#include "build/build_config.h"
#include "mojo/public/cpp/bindings/receiver.h"

namespace crux_vpn {

class CruxVpnService;

class CruxVpnServiceObserver : public mojom::ServiceObserver {
 public:
  CruxVpnServiceObserver();
  ~CruxVpnServiceObserver() override;
  CruxVpnServiceObserver(const CruxVpnServiceObserver&) = delete;
  CruxVpnServiceObserver& operator=(const CruxVpnServiceObserver&) = delete;

  void Observe(CruxVpnService* service);

  // mojom::ServiceObserver overrides:
  void OnPurchasedStateChanged(
      mojom::PurchasedState state,
      const std::optional<std::string>& description) override {}
#if !BUILDFLAG(IS_ANDROID)
  void OnConnectionStateChanged(mojom::ConnectionState state) override {}
  void OnSelectedRegionChanged(mojom::RegionPtr region) override {}
  void OnSmartProxyRoutingStateChanged(bool enabled) override {}
  void OnAgentFailure() override {}
#endif  // !BUILDFLAG(IS_ANDROID)

 private:
  mojo::Receiver<mojom::ServiceObserver> receiver_{this};
};

}  // namespace crux_vpn

#endif  // CRUX_COMPONENTS_CRUX_VPN_BROWSER_CRUX_VPN_SERVICE_OBSERVER_H_
