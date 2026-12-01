/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_ISSUERS_URL_REQUEST_ISSUERS_URL_REQUEST_JSON_READER_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_ISSUERS_URL_REQUEST_ISSUERS_URL_REQUEST_JSON_READER_UTIL_H_

#include <optional>

#include "crux/components/crux_ads/core/internal/account/issuers/token_issuers/token_issuer_value_util.h"

namespace base {
class DictValue;
}  // namespace base

namespace crux_ads::json::reader {

std::optional<int> ParsePing(const base::DictValue& dict);

std::optional<TokenIssuersInfo> ParseTokenIssuers(const base::DictValue& dict);

}  // namespace crux_ads::json::reader

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_ISSUERS_URL_REQUEST_ISSUERS_URL_REQUEST_JSON_READER_UTIL_H_
