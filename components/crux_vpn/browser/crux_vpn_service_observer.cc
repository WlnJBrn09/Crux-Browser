/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_vpn/browser/crux_vpn_service_observer.h"

#include <utility>

#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"

namespace crux_vpn {

CruxVpnServiceObserver::CruxVpnServiceObserver() = default;

CruxVpnServiceObserver::~CruxVpnServiceObserver() = default;

void CruxVpnServiceObserver::Observe(CruxVpnService* service) {
  if (!service)
    return;

  if (service->IsCruxVPNEnabled()) {
    receiver_.reset();
    mojo::PendingRemote<mojom::ServiceObserver> listener;
    receiver_.Bind(listener.InitWithNewPipeAndPassReceiver());
    service->AddObserver(std::move(listener));
  }
}

}  // namespace crux_vpn
