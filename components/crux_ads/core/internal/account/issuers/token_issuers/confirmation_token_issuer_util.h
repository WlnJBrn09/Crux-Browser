/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_ISSUERS_TOKEN_ISSUERS_CONFIRMATION_TOKEN_ISSUER_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_ISSUERS_TOKEN_ISSUERS_CONFIRMATION_TOKEN_ISSUER_UTIL_H_

namespace crux_ads {

struct IssuersInfo;

bool IsConfirmationTokenIssuerValid(const IssuersInfo& issuers);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_ISSUERS_TOKEN_ISSUERS_CONFIRMATION_TOKEN_ISSUER_UTIL_H_
