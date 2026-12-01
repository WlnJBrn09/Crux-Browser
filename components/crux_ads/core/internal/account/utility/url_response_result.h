/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_URL_RESPONSE_RESULT_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_URL_RESPONSE_RESULT_H_

#include <string>
#include <utility>

#include "base/types/expected.h"

namespace crux_ads {

struct UrlResponseErrorInfo {
  std::string message;
  bool should_retry = false;
};

template <typename T>
using UrlResponseResult = base::expected<T, UrlResponseErrorInfo>;

[[nodiscard]] inline base::unexpected<UrlResponseErrorInfo> UrlResponseError(
    UrlResponseErrorInfo error) {
  return base::unexpected(std::move(error));
}

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_URL_RESPONSE_RESULT_H_
