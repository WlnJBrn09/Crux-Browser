/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ACCOUNT_ENDPOINTS_SERVICE_TOKEN_H_
#define CRUX_COMPONENTS_CRUX_ACCOUNT_ENDPOINTS_SERVICE_TOKEN_H_

#include "crux/components/crux_account/endpoints/error_body.h"
#include "crux/components/crux_account/endpoints/service_token_bodies.h"
#include "crux/components/endpoint_client/crux_endpoint.h"
#include "crux/components/endpoint_client/request_types.h"
#include "crux/components/endpoint_client/response.h"

namespace crux_account::endpoints {

using ServiceToken = endpoint_client::CruxEndpoint<
    "accounts.bsg",
    "/v2/auth/service_token",
    endpoint_client::Post<ServiceTokenRequestBody>,
    endpoint_client::Response<ServiceTokenSuccessBody, ErrorBody>>;

}  // namespace crux_account::endpoints

#endif  // CRUX_COMPONENTS_CRUX_ACCOUNT_ENDPOINTS_SERVICE_TOKEN_H_
