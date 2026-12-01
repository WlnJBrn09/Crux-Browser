/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_NET_CRUX_REDUCE_LANGUAGE_NETWORK_DELEGATE_HELPER_H_
#define CRUX_BROWSER_NET_CRUX_REDUCE_LANGUAGE_NETWORK_DELEGATE_HELPER_H_

#include "crux/browser/net/url_context.h"

struct CruxRequestInfo;

namespace net {
class HttpRequestHeaders;
}  // namespace net

namespace crux {

template <template <typename> class T>
int OnBeforeStartTransaction_ReduceLanguageWork(
    net::HttpRequestHeaders* headers,
    const ResponseCallback& next_callback,
    T<CruxRequestInfo> ctx);

}  // namespace crux

#endif  // CRUX_BROWSER_NET_CRUX_REDUCE_LANGUAGE_NETWORK_DELEGATE_HELPER_H_
