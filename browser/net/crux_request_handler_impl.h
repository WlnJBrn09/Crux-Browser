/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_NET_CRUX_REQUEST_HANDLER_IMPL_H_
#define CRUX_BROWSER_NET_CRUX_REQUEST_HANDLER_IMPL_H_

#include <cstdint>
#include <map>
#include <vector>

#include "base/memory/scoped_refptr.h"
#include "base/memory/weak_ptr.h"
#include "crux/browser/net/crux_request_handler.h"
#include "crux/browser/net/url_context.h"
#include "content/public/browser/browser_thread.h"
#include "net/base/completion_once_callback.h"

class GURL;

namespace net {
class HttpRequestHeaders;
class HttpResponseHeaders;
}  // namespace net

// Production implementation of CruxRequestHandler. Wires up the concrete
// network-stack hooks (adblock, site hacks, static redirects, etc.).
template <template <typename> class T>
class CruxRequestHandlerImpl : public CruxRequestHandler<T> {
 public:
  CruxRequestHandlerImpl();
  CruxRequestHandlerImpl(const CruxRequestHandlerImpl&) = delete;
  CruxRequestHandlerImpl& operator=(const CruxRequestHandlerImpl&) = delete;
  ~CruxRequestHandlerImpl() override;

  bool IsRequestIdentifierValid(uint64_t request_identifier);

  int OnBeforeURLRequest(T<crux::CruxRequestInfo> ctx,
                         net::CompletionOnceCallback callback,
                         GURL* new_url) override;

  int OnBeforeStartTransaction(T<crux::CruxRequestInfo> ctx,
                               net::CompletionOnceCallback callback,
                               net::HttpRequestHeaders* headers) override;
  int OnHeadersReceived(
      T<crux::CruxRequestInfo> ctx,
      net::CompletionOnceCallback callback,
      const net::HttpResponseHeaders* original_response_headers,
      scoped_refptr<net::HttpResponseHeaders>* override_response_headers,
      GURL* allowed_unsafe_redirect_url) override;

  void OnURLRequestDestroyed(T<crux::CruxRequestInfo> ctx) override;
  void RunCallbackForRequestIdentifier(uint64_t request_identifier, int rv);

 private:
  void SetupCallbacks();
  void RunNextCallback(T<crux::CruxRequestInfo> ctx);

  std::vector<crux::OnBeforeURLRequestCallback<T>>
      before_url_request_callbacks_;
  std::vector<crux::OnBeforeStartTransactionCallback<T>>
      before_start_transaction_callbacks_;
  std::vector<crux::OnHeadersReceivedCallback<T>> headers_received_callbacks_;

  std::map<uint64_t, net::CompletionOnceCallback> callbacks_;

  base::WeakPtrFactory<CruxRequestHandlerImpl> weak_factory_{this};
};

#endif  // CRUX_BROWSER_NET_CRUX_REQUEST_HANDLER_IMPL_H_
