/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_EMAIL_ALIASES_EMAIL_ALIASES_ENDPOINTS_H_
#define CRUX_COMPONENTS_EMAIL_ALIASES_EMAIL_ALIASES_ENDPOINTS_H_

#include "crux/components/email_aliases/email_aliases_api.h"
#include "crux/components/endpoint_client/crux_endpoint.h"
#include "crux/components/endpoint_client/request_types.h"
#include "crux/components/endpoint_client/response.h"

namespace email_aliases::endpoints {

using AliasList = endpoint_client::CruxEndpoint<
    "aliases",
    "/manage?status=active",
    endpoint_client::Get,
    endpoint_client::Response<AliasListResponse, ErrorMessage>>;

using GenerateAlias = endpoint_client::CruxEndpoint<
    "aliases",
    "/manage",
    endpoint_client::Post<>,
    endpoint_client::Response<GenerateAliasResponse, ErrorMessage>>;

using UpdateAlias = endpoint_client::CruxEndpoint<
    "aliases",
    "/manage",
    endpoint_client::Put<UpdateAliasRequest>,
    endpoint_client::Response<AliasEditedResponse, ErrorMessage>>;

using DeleteAlias = endpoint_client::CruxEndpoint<
    "aliases",
    "/manage",
    endpoint_client::Delete<DeleteAliasRequest>,
    endpoint_client::Response<AliasEditedResponse, ErrorMessage>>;

}  // namespace email_aliases::endpoints

#endif  // CRUX_COMPONENTS_EMAIL_ALIASES_EMAIL_ALIASES_ENDPOINTS_H_
