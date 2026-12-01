/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_NET_CRUX_SYSTEM_REQUEST_HANDLER_H_
#define CRUX_BROWSER_NET_CRUX_SYSTEM_REQUEST_HANDLER_H_

#include <string>

namespace network {
struct ResourceRequest;
}

namespace crux {

std::string CruxServicesKeyForTesting();

void AddCruxServicesKeyHeader(network::ResourceRequest* url_request);

network::ResourceRequest OnBeforeSystemRequest(
    const network::ResourceRequest& url_request);

}  // namespace crux

#endif  // CRUX_BROWSER_NET_CRUX_SYSTEM_REQUEST_HANDLER_H_
