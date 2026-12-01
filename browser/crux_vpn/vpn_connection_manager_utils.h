/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_VPN_VPN_CONNECTION_MANAGER_UTILS_H_
#define CRUX_BROWSER_CRUX_VPN_VPN_CONNECTION_MANAGER_UTILS_H_

#include <memory>

#include "base/memory/scoped_refptr.h"

namespace network {
class SharedURLLoaderFactory;
}  // namespace network

class PrefService;

namespace crux_vpn {

class CruxVPNConnectionManager;

std::unique_ptr<CruxVPNConnectionManager> CreateCruxVPNConnectionManager(
    scoped_refptr<network::SharedURLLoaderFactory> url_loader_factory,
    PrefService* local_prefs);

}  // namespace crux_vpn

#endif  // CRUX_BROWSER_CRUX_VPN_VPN_CONNECTION_MANAGER_UTILS_H_
