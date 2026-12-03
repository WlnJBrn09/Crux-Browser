/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/net/dns/onion_hostname_resolution.h"

#include "crux/components/tor/buildflags/buildflags.h"
#include "net/base/url_util.h"
#include "net/dns/resolve_context.h"
#include "net/url_request/url_request_context.h"

namespace net {

bool IsOnionHostnameResolutionBlocked(const ResolveContext* resolve_context,
                                      std::string_view hostname) {
#if BUILDFLAG(ENABLE_TOR)
  if (!IsOnionHostname(hostname)) {
    return false;
  }
  // Fail closed: with no resolve/request context we cannot prove this
  // lookup belongs to a Tor profile, and letting it through would leak the
  // .onion name to the system resolver or DoH.
  if (!resolve_context) {
    return true;
  }
  const URLRequestContext* url_request_context =
      resolve_context->url_request_context();
  return !url_request_context ||
         url_request_context->tor_mode() ==
             URLRequestContext::TorMode::kDisabled;
#else
  // Without Tor there is no context that may resolve .onion names.
  return IsOnionHostname(hostname);
#endif  // BUILDFLAG(ENABLE_TOR)
}

}  // namespace net
