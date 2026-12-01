/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ACCOUNT_STATE_INTERNAL_H_
#define CRUX_COMPONENTS_CRUX_ACCOUNT_STATE_INTERNAL_H_

#include <concepts>
#include <type_traits>
#include <utility>

#include "base/types/expected.h"
#include "crux/components/crux_account/endpoints/error_body.h"
#include "crux/components/crux_account/mojom/crux_account.mojom.h"

namespace crux_account::internal {

template <typename Error>
using ClientErrorOf = typename std::remove_cvref_t<
    decltype(std::declval<Error>().get_client_error())>::element_type;

template <typename Error>
using ClientErrorCodeOf = decltype(ClientErrorOf<Error>::error_code);

template <typename Error>
using ServerErrorOf = typename std::remove_cvref_t<
    decltype(std::declval<Error>().get_server_error())>::element_type;

template <typename Error>
using ServerErrorCodeOf = decltype(ServerErrorOf<Error>::error_code);

template <typename Error, typename ClientErrorCode>
  requires std::same_as<ClientErrorCode, ClientErrorCodeOf<Error>>
auto MakeClientError(ClientErrorCode client_error_code) {
  return Error::NewClientError(ClientErrorOf<Error>::New(client_error_code));
}

template <typename Error>
auto MakeCalledInWrongStateError() {
  return base::unexpected(
      MakeClientError<Error>(ClientErrorCodeOf<Error>::kCalledInWrongState));
}

template <typename Error>
auto MakeVerificationTokenDecryptionFailedError() {
  return base::unexpected(MakeClientError<Error>(
      ClientErrorCodeOf<Error>::kVerificationTokenDecryptionFailed));
}

template <typename Error>
auto MakeAuthenticationTokenDecryptionFailedError() {
  return base::unexpected(MakeClientError<Error>(
      ClientErrorCodeOf<Error>::kAuthenticationTokenDecryptionFailed));
}

template <typename ServerErrorCode>
auto MakeServerErrorCode(endpoints::ErrorBody error_body) {
  if (error_body.code.is_none()) {
    return ServerErrorCode::kNull;
  } else if (error_body.code.is_int()) {
    if (const auto error_code =
            static_cast<ServerErrorCode>(error_body.code.GetInt());
        mojom::IsKnownEnumValue(error_code)) {
      return error_code;
    }
  }

  return ServerErrorCode::kUnknown;
}

template <typename Error, typename ServerErrorCode>
  requires std::same_as<ServerErrorCode, ServerErrorCodeOf<Error>>
auto MakeServerError(int net_error_or_http_status,
                     ServerErrorCode server_error_code) {
  return Error::NewServerError(
      ServerErrorOf<Error>::New(net_error_or_http_status, server_error_code));
}

template <typename Error>
auto MakeServerError(int net_error_or_http_status,
                     endpoints::ErrorBody error_body) {
  return MakeServerError<Error>(
      net_error_or_http_status,
      MakeServerErrorCode<ServerErrorCodeOf<Error>>(std::move(error_body)));
}

}  // namespace crux_account::internal

#endif  // CRUX_COMPONENTS_CRUX_ACCOUNT_STATE_INTERNAL_H_
