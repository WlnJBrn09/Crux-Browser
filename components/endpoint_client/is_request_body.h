/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_ENDPOINT_CLIENT_IS_REQUEST_BODY_H_
#define CRUX_COMPONENTS_ENDPOINT_CLIENT_IS_REQUEST_BODY_H_

#include "crux/components/endpoint_client/has_to_value.h"
#include "crux/components/endpoint_client/is_protobuf_message.h"

namespace endpoint_client::internal {

// A JSON request body has a ToValue().
template <typename RequestBody>
concept IsJSONRequestBody = HasToValue<RequestBody>;

// A Protobuf request body is a Protobuf message.
template <typename RequestBody>
concept IsProtobufRequestBody = IsProtobufMessage<RequestBody>;

// A request body is either a JSON request body or a Protobuf request body.
template <typename RequestBody>
concept IsRequestBody =
    IsJSONRequestBody<RequestBody> || IsProtobufRequestBody<RequestBody>;

}  // namespace endpoint_client::internal

#endif  // CRUX_COMPONENTS_ENDPOINT_CLIENT_IS_REQUEST_BODY_H_
