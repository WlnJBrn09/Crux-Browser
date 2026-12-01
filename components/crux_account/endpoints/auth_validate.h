/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ACCOUNT_ENDPOINTS_AUTH_VALIDATE_H_
#define CRUX_COMPONENTS_CRUX_ACCOUNT_ENDPOINTS_AUTH_VALIDATE_H_

#include "crux/components/crux_account/endpoints/auth_validate_bodies.h"
#include "crux/components/crux_account/endpoints/error_body.h"
#include "crux/components/endpoint_client/crux_endpoint.h"
#include "crux/components/endpoint_client/request_types.h"
#include "crux/components/endpoint_client/response.h"

namespace crux_account::endpoints {

using AuthValidate = endpoint_client::CruxEndpoint<
    "accounts.bsg",
    "/v2/auth/validate",
    endpoint_client::Get,
    endpoint_client::Response<AuthValidateSuccessBody, ErrorBody>>;

}  // namespace crux_account::endpoints

#endif  // CRUX_COMPONENTS_CRUX_ACCOUNT_ENDPOINTS_AUTH_VALIDATE_H_
