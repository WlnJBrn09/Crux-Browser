/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_NET_CRUX_AD_BLOCK_CSP_NETWORK_DELEGATE_HELPER_H_
#define CRUX_BROWSER_NET_CRUX_AD_BLOCK_CSP_NETWORK_DELEGATE_HELPER_H_

#include "base/memory/scoped_refptr.h"
#include "crux/browser/net/url_context.h"

namespace net {
class HttpResponseHeaders;
}  // namespace net

class GURL;

namespace crux {

template <template <typename> class T>
int OnHeadersReceived_AdBlockCspWork(
    const net::HttpResponseHeaders* original_response_headers,
    scoped_refptr<net::HttpResponseHeaders>* override_response_headers,
    GURL* allowed_unsafe_redirect_url,
    const crux::ResponseCallback& next_callback,
    T<crux::CruxRequestInfo> ctx);

}  // namespace crux

#endif  // CRUX_BROWSER_NET_CRUX_AD_BLOCK_CSP_NETWORK_DELEGATE_HELPER_H_
