/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_NET_CRUX_COMMON_STATIC_REDIRECT_NETWORK_DELEGATE_HELPER_H_
#define CRUX_BROWSER_NET_CRUX_COMMON_STATIC_REDIRECT_NETWORK_DELEGATE_HELPER_H_

#include "crux/browser/net/url_context.h"

class GURL;

namespace crux {

template <template <typename> class T>
int OnBeforeURLRequest_CommonStaticRedirectWork(
    const ResponseCallback& next_callback,
    T<CruxRequestInfo> ctx);

int OnBeforeURLRequest_CommonStaticRedirectWorkForGURL(
    const GURL& url,
    GURL* new_url);

}  // namespace crux

#endif  // CRUX_BROWSER_NET_CRUX_COMMON_STATIC_REDIRECT_NETWORK_DELEGATE_HELPER_H_
