/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_NET_CRUX_SERVICE_KEY_NETWORK_DELEGATE_HELPER_H_
#define CRUX_BROWSER_NET_CRUX_SERVICE_KEY_NETWORK_DELEGATE_HELPER_H_

#include "crux/browser/net/url_context.h"

namespace crux {

template <template <typename> class T>
int OnBeforeStartTransaction_BraveServiceKey(
    net::HttpRequestHeaders* headers,
    const ResponseCallback& next_callback,
    T<CruxRequestInfo> ctx);

}  // namespace crux

#endif  // CRUX_BROWSER_NET_CRUX_SERVICE_KEY_NETWORK_DELEGATE_HELPER_H_
