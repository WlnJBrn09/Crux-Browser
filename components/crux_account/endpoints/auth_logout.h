/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ACCOUNT_ENDPOINTS_AUTH_LOGOUT_H_
#define CRUX_COMPONENTS_CRUX_ACCOUNT_ENDPOINTS_AUTH_LOGOUT_H_

#include "crux/components/endpoint_client/crux_endpoint.h"
#include "crux/components/endpoint_client/request_types.h"
#include "crux/components/endpoint_client/response.h"

namespace crux_account::endpoints {

using AuthLogout = endpoint_client::CruxEndpoint<"accounts.bsg",
                                                  "/v2/auth/logout",
                                                  endpoint_client::Post<>,
                                                  endpoint_client::Response<>>;

}  // namespace crux_account::endpoints

#endif  // CRUX_COMPONENTS_CRUX_ACCOUNT_ENDPOINTS_AUTH_LOGOUT_H_
