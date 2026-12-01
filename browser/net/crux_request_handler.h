/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_NET_CRUX_REQUEST_HANDLER_H_
#define CRUX_BROWSER_NET_CRUX_REQUEST_HANDLER_H_

#include "base/memory/scoped_refptr.h"
#include "crux/browser/net/url_context.h"
#include "net/base/completion_once_callback.h"

class GURL;

namespace net {
class HttpRequestHeaders;
class HttpResponseHeaders;
}  // namespace net

// Interface for the different network stack hooks (similar to capabilities of
// the WebRequest API). CruxRequestHandlerImpl is the production impl.
// This interface exists so consumers such as CruxProxyingURLLoaderFactory can
// be unit tested with a fake handler, without pulling in adblock or other
// network-delegate dependencies.
template <template <typename> class T>
class CruxRequestHandler {
 public:
  virtual ~CruxRequestHandler() = default;

  virtual int OnBeforeURLRequest(T<crux::CruxRequestInfo> ctx,
                                 net::CompletionOnceCallback callback,
                                 GURL* new_url) = 0;

  virtual int OnBeforeStartTransaction(T<crux::CruxRequestInfo> ctx,
                                       net::CompletionOnceCallback callback,
                                       net::HttpRequestHeaders* headers) = 0;

  virtual int OnHeadersReceived(
      T<crux::CruxRequestInfo> ctx,
      net::CompletionOnceCallback callback,
      const net::HttpResponseHeaders* original_response_headers,
      scoped_refptr<net::HttpResponseHeaders>* override_response_headers,
      GURL* allowed_unsafe_redirect_url) = 0;

  virtual void OnURLRequestDestroyed(T<crux::CruxRequestInfo> ctx) = 0;

 protected:
  CruxRequestHandler() = default;
};

#endif  // CRUX_BROWSER_NET_CRUX_REQUEST_HANDLER_H_
