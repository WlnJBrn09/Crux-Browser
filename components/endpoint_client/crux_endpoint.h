/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_ENDPOINT_CLIENT_CRUX_ENDPOINT_H_
#define CRUX_COMPONENTS_ENDPOINT_CLIENT_CRUX_ENDPOINT_H_

#include <string_view>

#include "crux/components/endpoint_client/is_request.h"
#include "crux/components/endpoint_client/is_response.h"
#include "crux/components/endpoint_client/static_string.h"
#include "url/gurl.h"

namespace endpoint_client {

namespace internal {

GURL MakeCruxServiceURL(std::string_view prefix, std::string_view path);

}  // namespace internal

template <internal::StaticString Prefix,
          internal::StaticString Path,
          internal::IsRequest RequestT,
          internal::IsResponse ResponseT>
struct CruxEndpoint {
  using Request = RequestT;
  using Response = ResponseT;

  static GURL URL() {
    return internal::MakeCruxServiceURL(Prefix.value, Path.value);
  }
};

}  // namespace endpoint_client

#endif  // CRUX_COMPONENTS_ENDPOINT_CLIENT_CRUX_ENDPOINT_H_
